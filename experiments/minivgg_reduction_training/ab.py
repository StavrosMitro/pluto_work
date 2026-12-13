"""Paired FP32 training with a left fold or a balanced reduction tree on CPU.

Conv uses a common batched GEMM to generate lane partials. BatchNorm carries
the same accumulator between tiles in both modes. The tree and the lane
grouping are a host model for sensitivity testing, not an Ara ISA emulator.
"""
import argparse
import copy
import ctypes
import json
from pathlib import Path
import sys
import time

import numpy as np
from PIL import Image
import torch
from torch import nn
import torch.nn.functional as F


def _sum_rows(values, tile, pairwise):
    """Sum FP32 rows, preserving the accumulator between consecutive tiles."""
    result = np.empty(values.shape[0], dtype=np.float32)
    work = np.empty(tile, dtype=np.float32)
    for row in range(values.shape[0]):
        acc = np.float32(0)
        for start in range(0, values.shape[1], tile):
            count = min(tile, values.shape[1] - start)
            if pairwise:
                work[:count] = values[row, start:start + count]
                while count > 1:
                    pairs = count // 2
                    for i in range(pairs):
                        work[i] = work[2 * i] + work[2 * i + 1]
                    if count % 2:
                        work[pairs] = work[count - 1]
                    count = pairs + count % 2
                acc = acc + work[0]
            else:
                for i in range(start, start + count):
                    acc = acc + values[row, i]
        result[row] = acc
    return result


def load_reducer():
    library = Path(__file__).resolve().with_name('reduce.so')
    if not library.is_file():
        from numba import njit
        return njit(fastmath=False)(_sum_rows)

    function = ctypes.CDLL(str(library)).sum_rows
    pointer = np.ctypeslib.ndpointer(dtype=np.float32, flags='C_CONTIGUOUS')
    function.argtypes = [pointer, pointer, pointer, ctypes.c_size_t, ctypes.c_size_t,
                         ctypes.c_size_t, ctypes.c_int]
    function.restype = None

    def native(values, tile, pairwise):
        rows, columns = values.shape
        result = np.empty(rows, dtype=np.float32)
        work = np.empty(tile, dtype=np.float32)
        function(values, result, work, rows, columns, tile, pairwise)
        return result

    return native


sum_rows = load_reducer()


def reduce_last(values, tile, pairwise):
    rows = values.detach().contiguous().view(-1, values.shape[-1]).numpy()
    return torch.from_numpy(sum_rows(rows, tile, pairwise)).reshape(values.shape[:-1])


def conv_dweight(x, dy, weight_shape, lanes, pairwise):
    """Group spatial positions into lanes, then reduce one row per weight."""
    patches = F.unfold(x, kernel_size=3, padding=1)
    gradients = dy.flatten(2)
    pad = -patches.shape[-1] % lanes
    if pad:
        patches = F.pad(patches, (0, pad))
        gradients = F.pad(gradients, (0, pad))
    columns = patches.shape[1]
    channels = gradients.shape[1]
    patches_by_lane = patches.unflatten(2, (-1, lanes)).permute(3, 1, 0, 2).reshape(lanes, columns, -1)
    gradients_by_lane = gradients.unflatten(2, (-1, lanes)).permute(3, 1, 0, 2).reshape(lanes, channels, -1)
    partials = torch.bmm(gradients_by_lane, patches_by_lane.transpose(1, 2))
    return reduce_last(partials.permute(1, 2, 0), lanes, pairwise).reshape(weight_shape)


class ConvWithReduction(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x, weight, bias, lanes, pairwise):
        ctx.save_for_backward(x, weight)
        ctx.lanes = lanes
        ctx.pairwise = pairwise
        return F.conv2d(x, weight, bias, padding=1)

    @staticmethod
    def backward(ctx, dy):
        x, weight = ctx.saved_tensors
        dx = torch.nn.grad.conv2d_input(x.shape, weight, dy, padding=1) if ctx.needs_input_grad[0] else None
        dw = conv_dweight(x, dy, weight.shape, ctx.lanes, ctx.pairwise)
        db = dy.sum(dim=(0, 2, 3))
        return dx, dw, db, None, None


class BatchNormWithReduction(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x, weight, bias, running_mean, running_var, eps, momentum, tile, pairwise):
        # Flatten per channel in N, H, W order, including for the NC head.
        rows = x.transpose(0, 1).reshape(x.shape[1], -1)
        count = rows.shape[1]
        mean = reduce_last(rows, tile, pairwise) / count
        centered = rows - mean[:, None]
        var = reduce_last(centered.square(), tile, pairwise) / count
        inv_std = (var + eps).rsqrt()
        xhat = centered * inv_std[:, None]
        running_mean.mul_(1 - momentum).add_(mean, alpha=momentum)
        running_var.mul_(1 - momentum).add_(var * (count / (count - 1)), alpha=momentum)
        ctx.save_for_backward(xhat, inv_std, weight)
        ctx.tile = tile
        ctx.pairwise = pairwise
        normalized = xhat * weight[:, None] + bias[:, None]
        return normalized.reshape(x.transpose(0, 1).shape).transpose(0, 1).contiguous()

    @staticmethod
    def backward(ctx, dy):
        xhat, inv_std, weight = ctx.saved_tensors
        rows = dy.transpose(0, 1).reshape(dy.shape[1], -1)
        count = rows.shape[1]
        db = reduce_last(rows, ctx.tile, ctx.pairwise)
        dw = reduce_last(rows * xhat, ctx.tile, ctx.pairwise)
        dx = (rows - (db / count)[:, None] - xhat * (dw / count)[:, None]) * (weight * inv_std)[:, None]
        dx = dx.reshape(dy.transpose(0, 1).shape).transpose(0, 1).contiguous()
        return dx, dw, db, None, None, None, None, None, None


class ReductionConv(nn.Conv2d):
    def forward(self, x):
        return ConvWithReduction.apply(x, self.weight, self.bias, self.lanes, self.pairwise)


class ReductionBN(nn.BatchNorm2d):
    def _check_input_dim(self, x):
        if x.ndim not in (2, 4):
            raise ValueError(f'expected NC or NCHW; got shape {tuple(x.shape)}')

    def forward(self, x):
        if not self.training:
            return super().forward(x)
        self.num_batches_tracked.add_(1)
        return BatchNormWithReduction.apply(
            x, self.weight, self.bias, self.running_mean, self.running_var,
            self.eps, self.momentum, self.tile, self.pairwise,
        )


def install_reductions(model, pairwise, scope, lanes, bn_tile):
    if scope in ('dweights', 'both'):
        for name in ('conv1', 'conv2'):
            old = getattr(model, name)
            new = ReductionConv(old.in_channels, old.out_channels, 3, padding=1)
            new.load_state_dict(old.state_dict())
            new.lanes, new.pairwise = lanes, pairwise
            setattr(model, name, new)
    if scope in ('batchnorm', 'both'):
        for i in range(1, 6):
            name = f'bn{i}'
            old = getattr(model, name)
            new = ReductionBN(old.num_features, eps=old.eps, momentum=old.momentum)
            new.load_state_dict(old.state_dict())
            new.tile, new.pairwise = bn_tile, pairwise
            setattr(model, name, new)


class Cifar10:
    def __init__(self, path, train):
        expected = 50000 if train else 10000
        if path.is_file():
            if path.stat().st_size != 60000 * 3073:
                raise ValueError(f'expected 60000 CIFAR-10 records in {path}')
            offset = 0 if train else 50000 * 3073
            records = np.memmap(path, dtype=np.uint8, mode='r', offset=offset, shape=(expected, 3073))
            self.load_records(records, expected)
            return

        sources = [path / f'data_batch_{i}.bin' for i in range(1, 6)] if train else [path / 'test_batch.bin']
        if all(p.is_file() for p in sources):
            records = np.concatenate([np.fromfile(p, dtype=np.uint8).reshape(-1, 3073) for p in sources])
            self.load_records(records, expected)
        else:
            self.official = False
            filename = path / ('train.list' if train else 'val.list')
            items = [line.split(maxsplit=1) for line in filename.read_text().splitlines() if line.strip()]
            self.y = np.array([int(label) for label, _ in items], dtype=np.int64)
            self.x = [path / name for _, name in items]

    def load_records(self, records, expected):
        if records.shape != (expected, 3073) or records[:, 0].max() >= 10:
            raise ValueError('invalid CIFAR-10 binary split')
        self.official = True
        self.y = records[:, 0].astype(np.int64)
        self.x = records[:, 1:].reshape(-1, 3, 32, 32)

    def batch(self, indices):
        if self.official:
            pixels = self.x[indices]
        else:
            images = []
            for i in indices:
                with Image.open(self.x[i]) as image:
                    images.append(np.asarray(image.convert('RGB')))
            pixels = np.stack(images).transpose(0, 3, 1, 2).copy()
        x = torch.from_numpy(pixels).float().mul_(1 / 127.5).sub_(1)
        y = torch.from_numpy(self.y[indices])
        return x, y


def top1(model, data, count, batch_size):
    model.eval()
    predictions, labels, loss = [], [], 0.0
    with torch.inference_mode():
        for start in range(0, count, batch_size):
            x, y = data.batch(np.arange(start, min(start + batch_size, count)))
            logits = model(x)
            loss += F.cross_entropy(logits, y, reduction='sum').item()
            predictions.append(logits.argmax(1))
            labels.append(y)
    p = torch.cat(predictions)
    return (p == torch.cat(labels)).sum().item(), loss / count, p


def evaluate(models, data, count, batch, tag):
    a, b = [top1(model, data, count, batch) for model in models]
    metrics = dict(
        ordered_correct=a[0], pairwise_correct=b[0], ordered_loss=a[1], pairwise_loss=b[1],
        images=count, delta_pp=(b[0] - a[0]) * 100 / count,
        prediction_disagreements=(a[2] != b[2]).sum().item(),
    )
    print(f'{tag} top1 ordered={a[0]}/{count} pairwise={b[0]}/{count} '
          f'delta_pp={metrics["delta_pp"]:+.3f} loss={a[1]:.6f}/{b[1]:.6f} '
          f'prediction_disagreements={metrics["prediction_disagreements"]}/{count}', flush=True)
    return metrics


def relative_error(a, b):
    a, b = a.detach().double(), b.detach().double()
    return ((a - b).norm() / a.norm().clamp_min(1e-30)).item()


def optimizer_for(model, lr):
    matrices, vectors = [], []
    for parameter in model.parameters():
        (matrices if parameter.ndim > 1 else vectors).append(parameter)
    return torch.optim.SGD(
        [{'params': matrices, 'weight_decay': 5e-4}, {'params': vectors}],
        lr=lr, momentum=0.9,
    )


def save_atomic(data, path):
    temporary = path.with_suffix(path.suffix + '.tmp')
    torch.save(data, temporary)
    temporary.replace(path)


def write_metrics(data, path):
    temporary = path.with_suffix(path.suffix + '.tmp')
    temporary.write_text(json.dumps(data, indent=2) + '\n')
    temporary.replace(path)


def epoch_batches(order, batch):
    # A single leftover example joins the previous batch so BN5 can train.
    stop = len(order)
    limit = stop - int(stop % batch == 1)
    for start in range(0, limit, batch):
        end = min(start + batch, stop)
        if stop - end == 1:
            end = stop
        yield order[start:end]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data', type=Path, default=Path.home() / 'local_cifar10')
    parser.add_argument('--vggnet', type=Path, default=Path.home() / 'vggnet')
    parser.add_argument('--checkpoint', type=Path, help='CIFAR-10 MiniVGG state_dict to fine-tune')
    parser.add_argument('--scope', choices=('both', 'dweights', 'batchnorm'), default='both')
    parser.add_argument('--alpha', type=float, default=1.0)
    parser.add_argument('--seed', type=int, default=1)
    parser.add_argument('--epochs', type=int, default=1)
    parser.add_argument('--steps', type=int, default=20, help='total update cap, 0 for full epochs')
    parser.add_argument('--batch', type=int, default=32)
    parser.add_argument('--eval-images', type=int, default=256, help='0 to use the whole evaluation split')
    parser.add_argument('--threads', type=int, default=4)
    parser.add_argument('--lanes', type=int, default=64)
    parser.add_argument('--bn-tile', type=int, default=256)
    parser.add_argument('--lr', type=float, default=0.01)
    parser.add_argument('--run-dir', type=Path, help='save paired epoch state and final weights')
    parser.add_argument('--eval-at-start', action='store_true', help='record the shared checkpoint baseline')
    parser.add_argument('--log-every', type=int, default=10)
    args = parser.parse_args()
    if min(args.epochs, args.threads, args.lanes, args.bn_tile, args.log_every) < 1 or args.batch < 2:
        parser.error('use positive epochs, threads and tile sizes, and batch >= 2')
    if min(args.steps, args.eval_images, args.seed) < 0:
        parser.error('steps, eval-images and seed must be nonnegative')

    torch.set_num_threads(args.threads)
    torch.set_num_interop_threads(1)
    torch.manual_seed(args.seed)
    torch.use_deterministic_algorithms(True)
    order = np.random.default_rng(args.seed)
    sys.path.insert(0, str(args.vggnet / 'experiments' / 'finetune'))
    from common import MiniVGG

    train, val = Cifar10(args.data, True), Cifar10(args.data, False)
    if len(train.y) < 2 or not len(val.y):
        raise ValueError('the data must have at least two training examples and one evaluation example')
    base = MiniVGG(alpha=args.alpha, num_classes=10)
    if args.checkpoint:
        base.load_state_dict(torch.load(args.checkpoint, map_location='cpu', weights_only=True))
    models = [copy.deepcopy(base), copy.deepcopy(base)]
    training_rng = torch.get_rng_state()
    for model, pairwise in zip(models, (False, True)):
        install_reductions(model, pairwise, args.scope, args.lanes, args.bn_tile)
    torch.set_rng_state(training_rng)
    optimizers = [optimizer_for(model, args.lr) for model in models]
    print(f'data={"official train/test" if train.official and val.official else "local train/val"} '
          f'train={len(train.y)} eval={len(val.y)} scope={args.scope} seed={args.seed} '
          f'batch={args.batch} lanes={args.lanes} bn_tile={args.bn_tile}', flush=True)

    a, b = models
    steps = 0
    completed = 0
    baseline = None
    count = min(len(val.y), args.eval_images) if args.eval_images else len(val.y)
    settings = {name: str(value) if isinstance(value, Path) else value for name, value in vars(args).items()}
    if args.run_dir:
        args.run_dir.mkdir(parents=True, exist_ok=True)
        state_path = args.run_dir / 'epoch_state.pt'
        if state_path.is_file():
            saved = torch.load(state_path, map_location='cpu', weights_only=True)
            if saved['settings'] != settings:
                raise ValueError(f'configuration differs from {state_path}')
            for model, weights in zip(models, saved['models']):
                model.load_state_dict(weights)
            for optimizer, state in zip(optimizers, saved['optimizers']):
                optimizer.load_state_dict(state)
            completed, steps, baseline = saved['completed'], saved['steps'], saved['baseline']
            torch.set_rng_state(saved['torch_rng'])
            order.bit_generator.state = saved['numpy_rng']
            print(f'RESUME completed_epochs={completed} steps={steps}', flush=True)
    if args.eval_at_start and baseline is None:
        baseline = evaluate(models, val, count, args.batch, 'BASELINE')
        if args.run_dir:
            write_metrics(baseline, args.run_dir / 'baseline.json')

    start = time.monotonic()
    for epoch in range(completed, args.epochs):
        if args.steps and steps >= args.steps:
            break
        epoch_steps, seen = 0, 0
        loss_totals = [0.0, 0.0]
        for optimizer in optimizers:
            for group in optimizer.param_groups:
                group['lr'] = args.lr * 0.1 ** (epoch // 12)
        for indices in epoch_batches(order.permutation(len(train.y)), args.batch):
            x, y = train.batch(indices)
            flip = torch.from_numpy(order.random(len(indices)) < 0.5)
            x = torch.where(flip[:, None, None, None], x.flip(-1), x)
            losses = []
            rng = torch.get_rng_state()
            for model, optimizer in zip(models, optimizers):
                model.train()
                torch.set_rng_state(rng)
                optimizer.zero_grad(set_to_none=True)
                loss = F.cross_entropy(model(x), y)
                if not torch.isfinite(loss):
                    raise RuntimeError(f'nonfinite loss at step {steps + 1}')
                loss.backward()
                optimizer.step()
                losses.append(loss.item())
            steps += 1
            epoch_steps += 1
            seen += len(indices)
            for i, loss in enumerate(losses):
                loss_totals[i] += loss * len(indices)
            if steps <= 3 or steps % args.log_every == 0:
                dw = [relative_error(getattr(a, name).weight.grad, getattr(b, name).weight.grad) for name in ('conv1', 'conv2')]
                stats = max(
                    (getattr(x, name) - getattr(y, name)).abs().max().item()
                    for x, y in zip(a.bns(), b.bns()) for name in ('running_mean', 'running_var')
                )
                bn_grad = max(
                    relative_error(getattr(x, name).grad, getattr(y, name).grad)
                    for x, y in zip(a.bns(), b.bns()) for name in ('weight', 'bias')
                )
                params = max((x - y).abs().max().item() for x, y in zip(a.parameters(), b.parameters()))
                print(f'epoch={epoch + 1} step={steps} loss={losses[0]:.8f}/{losses[1]:.8f} '
                      f'dW_rel_l2={dw[0]:.3g}/{dw[1]:.3g} bn_running_stats_max_abs={stats:.3g} '
                      f'bn_affine_grad_rel_l2={bn_grad:.3g} '
                      f'param_max_abs={params:.3g}', flush=True)
            if args.steps and steps >= args.steps:
                break
        if args.steps and steps >= args.steps and seen != len(train.y):
            break
        print(f'EPOCH epoch={epoch + 1}/{args.epochs} steps={epoch_steps} images={seen} '
              f'loss={loss_totals[0] / seen:.6f}/{loss_totals[1] / seen:.6f} '
              f'wall={time.monotonic() - start:.1f}s', flush=True)
        if args.run_dir:
            save_atomic(dict(
                settings=settings, completed=epoch + 1, steps=steps, baseline=baseline,
                models=[m.state_dict() for m in models],
                optimizers=[o.state_dict() for o in optimizers],
                torch_rng=torch.get_rng_state(), numpy_rng=order.bit_generator.state,
            ), state_path)

    metrics = evaluate(models, val, count, args.batch, 'FINAL')
    print(f'DONE steps={steps} wall={time.monotonic() - start:.1f}s', flush=True)
    if args.run_dir:
        for name, model in zip(('ordered', 'pairwise'), models):
            save_atomic(model.state_dict(), args.run_dir / f'{name}.pt')
        write_metrics(dict(settings=settings, steps=steps, baseline=baseline, final=metrics),
                      args.run_dir / 'summary.json')


if __name__ == '__main__':
    main()
