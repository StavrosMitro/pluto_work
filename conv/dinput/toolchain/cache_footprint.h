/* Private Pluto capacity repair, 2026-10-27.
 *
 * The legacy polynomial is only a seed. This check builds access relations
 * from ORIGINAL iteration domains and affine access/schedule matrices. Untiled
 * descendants are not removed. For each array, bound its range within a common
 * tile window; sum bounding-box volumes once per array. Windows allow any
 * integer anchor, relaxing tile alignment, so the bound is conservative.
 * This is a capacity bound on referenced elements, not a cache-miss model.
 */
#ifndef PLUTO_PRIVATE_CACHE_FOOTPRINT_H
#define PLUTO_PRIVATE_CACHE_FOOTPRINT_H

#include "constraints.h"
#include "program.h"
#include "pluto/pluto.h"
#include "pluto/matrix.h"
#include "isl/constraint.h"
#include "isl/ilp.h"
#include "isl/map.h"
#include "isl/space.h"
#include "isl/val.h"
#include <algorithm>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <string>
#include <vector>

static void capacity_error(const char *message) {
  fprintf(stderr, "[cache-footprint] ERROR: %s; no capacity-verified tile sizes returned\n", message);
  exit(EXIT_FAILURE);
}

static isl_constraint *capacity_affine_constraint(
    isl_basic_map *map, const int64_t *row, unsigned ndim, unsigned npar,
    unsigned out, int sign, int64_t extra, bool equality) {
  isl_local_space *space = isl_local_space_from_space(isl_basic_map_get_space(map));
  isl_constraint *c = equality ? isl_constraint_alloc_equality(space)
                               : isl_constraint_alloc_inequality(space);
  isl_ctx *ctx = isl_basic_map_get_ctx(map);
  for (unsigned i = 0; i < ndim; ++i)
    c = isl_constraint_set_coefficient_val(c, isl_dim_in, i,
          isl_val_int_from_si(ctx, sign * row[i]));
  for (unsigned i = 0; i < npar; ++i)
    c = isl_constraint_set_coefficient_val(c, isl_dim_param, i,
          isl_val_int_from_si(ctx, sign * row[ndim+i]));
  c = isl_constraint_set_coefficient_si(c, isl_dim_out, out, -sign);
  return isl_constraint_set_constant_val(c,
      isl_val_int_from_si(ctx, sign * row[ndim+npar] + extra));
}

/* Map original statement iterations to an array, or a relaxed tile window.
 * For d<band depth, the key fixes the enclosing point schedule exactly.
 * For band coordinates, anchor <= schedule < anchor+size. In particular, no
 * assumptions are made about iterator ordering, signs, skewing or halos.
 */
static isl_map *capacity_relation(isl_set *domain, const Stmt *stmt,
    const PlutoAccess *access, unsigned npar, unsigned depth,
    const std::vector<unsigned> &sizes) {
  unsigned outputs = access ? access->mat->nrows : depth + sizes.size();
  isl_space *space = isl_space_from_domain(isl_set_get_space(domain));
  space = isl_space_add_dims(space, isl_dim_out, outputs);
  isl_basic_map *map = isl_basic_map_universe(space);
  for (unsigned i = 0; i < outputs; ++i) {
    const int64_t *row = access ? access->mat->val[i] : stmt->trans->val[i];
    bool equality = access || i < depth;
    map = isl_basic_map_add_constraint(map, capacity_affine_constraint(
        map, row, stmt->dim, npar, i, 1, 0, equality));
    if (!equality)
      map = isl_basic_map_add_constraint(map, capacity_affine_constraint(
          map, row, stmt->dim, npar, i, -1, sizes[i-depth]-1, false));
  }
  isl_map *result = isl_map_intersect_domain(isl_map_from_basic_map(map),
                                           isl_set_copy(domain));
  if (access)
    result = isl_map_set_tuple_name(result, isl_dim_out, access->name);
  if (!result)
    capacity_error("cannot construct affine access/window relation");
  return result;
}

struct CapacityArray {
  isl_map *accesses = nullptr;
  std::vector<uint64_t> spans;
  uint64_t elements = 0;
};

static uint64_t capacity_sat_add(uint64_t a, uint64_t b) {
  uint64_t top = std::numeric_limits<uint64_t>::max();
  return b > top-a ? top : a+b;
}

static uint64_t capacity_sat_mul(uint64_t a, uint64_t b) {
  uint64_t top = std::numeric_limits<uint64_t>::max();
  return a && b > top/a ? top : a*b;
}

static uint64_t capacity_footprint(Band *band, PlutoProg *prog,
    const std::vector<unsigned> &sizes, bool report) {
  isl_ctx *ctx = isl_ctx_alloc();
  if (!ctx)
    capacity_error("cannot allocate ISL context");
  std::map<std::string, CapacityArray> arrays;
  unsigned depth = band->loop->depth;
  unsigned npar = prog->npar;
  for (unsigned s = 0; s < band->loop->nstmts; ++s) {
    const Stmt *stmt = band->loop->stmts[s];
    if (stmt->trans->nrows < depth+sizes.size())
      capacity_error("schedule is shorter than the tiled band");
    isl_set *domain = isl_set_from_pluto_constraints(stmt->domain, ctx);
    if (npar)
      domain = isl_set_move_dims(domain, isl_dim_param, 0,
                                isl_dim_set, stmt->dim, npar);
    domain = isl_set_reset_tuple_id(domain);
    if (!domain)
      capacity_error("cannot construct statement domain");
    for (int rw = 0; rw < 2; ++rw) {
      int count = rw ? stmt->nwrites : stmt->nreads;
      PlutoAccess **list = rw ? stmt->writes : stmt->reads;
      for (int a = 0; a < count; ++a) {
        const PlutoAccess *acc = list[a];
        if (!acc->name || acc->mat->ncols != stmt->dim+npar+1)
          capacity_error("unsupported access matrix layout");
        isl_map *window = capacity_relation(domain, stmt, nullptr, npar, depth, sizes);
        isl_map *access = capacity_relation(domain, stmt, acc, npar, depth, sizes);
        isl_map *relation = isl_map_apply_range(isl_map_reverse(window), access);
        CapacityArray &array = arrays[acc->name];
        array.accesses = array.accesses ? isl_map_union(array.accesses, relation) : relation;
        if (!array.accesses)
          capacity_error("incompatible accesses to the same array");
      }
    }
    isl_set_free(domain);
  }
  uint64_t total = 0;
  for (auto &entry : arrays) {
    CapacityArray &array = entry.second;
    // A^-1 ; A pairs array elements reachable in a shared window. Taking
    // coordinate-wise maximum deltas includes cross-access offsets and merges
    // reads/writes to the same array before bounding it (no double counting).
    isl_map *pairs = isl_map_apply_range(isl_map_reverse(isl_map_copy(array.accesses)),
                                         array.accesses);
    isl_set *deltas = isl_map_deltas(pairs);
    if (!deltas)
      capacity_error("cannot construct within-window address differences");
    int rank = isl_set_dim(deltas, isl_dim_set);
    int params = isl_set_dim(deltas, isl_dim_param);
    // Maximize across allowed parameter values too. If an untiled descendant
    // is unbounded, the resulting infinite footprint is rejected explicitly.
    if (params)
      deltas = isl_set_move_dims(deltas, isl_dim_set, rank, isl_dim_param, 0, params);
    int empty = isl_set_is_empty(deltas);
    if (empty < 0)
      capacity_error("failed to determine whether access domain is empty");
    uint64_t volume = empty ? 0 : 1;
    for (int d = 0; d < rank && !empty; ++d) {
      isl_val *value = isl_set_dim_max_val(isl_set_copy(deltas), d);
      if (!value || isl_val_is_int(value) != isl_bool_true ||
          isl_val_is_nonneg(value) != isl_bool_true) {
        isl_val_free(value);
        capacity_error("unbounded or unsupported inner-loop footprint");
      }
      uint64_t span = isl_val_cmp_si(value, LONG_MAX-1) > 0
          ? std::numeric_limits<uint64_t>::max()
          : static_cast<uint64_t>(isl_val_get_num_si(value))+1;
      isl_val_free(value);
      array.spans.push_back(span);
      volume = capacity_sat_mul(volume, span);
    }
    isl_set_free(deltas);
    array.elements = volume;
    total = capacity_sat_add(total, volume);
    if (report) {
      printf("[cache-footprint] array=%s spans=", entry.first.c_str());
      for (unsigned d = 0; d < array.spans.size(); ++d)
        printf("%s%llu", d ? "x" : "", (unsigned long long)array.spans[d]);
      printf(" elements=%llu\n", (unsigned long long)volume);
    }
  }
  isl_ctx_free(ctx);
  uint64_t bytes = capacity_sat_mul(total, prog->context->options->data_element_size);
  if (report)
    printf("[cache-footprint] bound_bytes=%llu budget_bytes=%llu\n",
           (unsigned long long)bytes,
           (unsigned long long)prog->context->options->cache_size);
  return bytes;
}

static std::vector<unsigned> pluto_capacity_checked_sizes(
    Band *band, PlutoProg *prog, const std::vector<unsigned> &seed) {
  uint64_t budget = prog->context->options->cache_size;
  if (!budget || !prog->context->options->data_element_size)
    capacity_error("cache and element sizes must be positive");
  for (unsigned size : seed)
    if (!size)
      capacity_error("zero initial tile extent");
  printf("[cache-footprint] initial candidate\n");
  uint64_t initial = capacity_footprint(band, prog, seed, true);
  if (initial <= budget) {
    printf("[cache-footprint] accepted scale=1024/1024\n");
    return seed;
  }
  const unsigned resolution = 1024;
  auto scaled = [&seed](unsigned scale) {
    std::vector<unsigned> result = seed;
    for (unsigned &size : result)
      size = std::max(1u, static_cast<unsigned>(uint64_t(size)*scale/1024));
    return result;
  };
  if (capacity_footprint(band, prog, scaled(0), false) > budget)
    capacity_error("even unit tiles exceed capacity with full untiled descendants");
  unsigned good = 0, bad = resolution;
  // Relaxed windows are nested as sizes decrease, making this capacity bound
  // monotone. Find the largest proportional scale on a 1/1024 grid. A coarse
  // integer divisor would unnecessarily halve every dimension at once.
  while (bad-good > 1) {
    unsigned mid = good+(bad-good)/2;
    if (capacity_footprint(band, prog, scaled(mid), false) <= budget)
      good = mid;
    else
      bad = mid;
  }
  std::vector<unsigned> result = scaled(good);
  printf("[cache-footprint] selected candidate\n");
  if (capacity_footprint(band, prog, result, true) > budget)
    capacity_error("internal final capacity verification failed");
  printf("[cache-footprint] accepted scale=%u/%u sizes=", good, resolution);
  for (unsigned i = 0; i < result.size(); ++i)
    printf("%s%u", i ? "," : "", result[i]);
  printf("\n");
  return result;
}
#endif
