/* Distinct cache lines per set of a box in a row-major array (v3.1).
 * Self-contained, so that tools/test_lines.cpp can check it against brute force. */
#ifndef PLUTO_PRIVATE_TSS_LINES_H
#define PLUTO_PRIVATE_TSS_LINES_H

#include <algorithm>
#include <cstdint>
#include <vector>

namespace tss {

/* Largest number of DISTINCT lines that fall into one cache set, for the box
 * with spans span0 (elements per dimension, clamped to ext) of a row-major
 * array with extents ext, strides stride (elements) and element size elem,
 * whose first element sits at byte offset rho of a line (line-aligned base).
 * L = line bytes, S = sets. ok = false if the box has too many rows.
 *
 * The box is cut into contiguous runs (trailing dimensions it covers fully
 * are merged into one run). Runs come in strictly increasing address order
 * and never overlap: with spans <= extents, the row-major index order is the
 * address order, and a run is at most one stride of the dimension above it.
 * So their line intervals have non-decreasing starts and ends, and runs that
 * share a line are merged in one pass: every line is counted once.
 *
 * Monotone in span0 for fixed rho: a larger box with the same first element
 * contains the smaller one, so its set of distinct lines is a superset. */
static int64_t box_lines_per_set(const std::vector<int64_t> &span0,
                                 const std::vector<int64_t> &ext,
                                 const std::vector<int64_t> &stride, int64_t elem,
                                 int64_t rho, int64_t L, int64_t S, bool &ok) {
  const int r = span0.size();
  if (r == 0)
    return 1;
  std::vector<int64_t> span(r);
  for (int m = 0; m < r; ++m)
    span[m] = std::max<int64_t>(1, std::min(span0[m], ext[m]));
  // Merge trailing dimensions that the box covers completely: contiguous.
  int q = r - 1;
  int64_t run = span[r - 1];
  while (q > 0 && span[q] == ext[q]) {
    --q;
    run = span[q] * stride[q];
  }
  uint64_t nruns = 1;
  for (int m = 0; m < q; ++m) {
    nruns *= (uint64_t)span[m];
    if (nruns > (1ull << 24)) {
      ok = false;
      return 0;
    }
  }
  std::vector<int64_t> diff(S + 1, 0), idx(q, 0);
  int64_t full = 0;
  auto add = [&](int64_t l0, int64_t l1) { // distinct lines l0..l1
    int64_t n = l1 - l0 + 1;
    full += n / S;
    int64_t rem = n % S;
    if (rem) {
      int64_t s0 = l0 % S, s1 = s0 + rem;
      if (s1 <= S) {
        diff[s0]++;
        diff[s1]--;
      } else {
        diff[s0]++;
        diff[S]--;
        diff[0]++;
        diff[s1 - S]--;
      }
    }
  };
  int64_t cur0 = -1, cur1 = -1;
  for (uint64_t k = 0; k < nruns; ++k) {
    int64_t start = 0;
    for (int m = 0; m < q; ++m)
      start += idx[m] * stride[m];
    int64_t b0 = start * elem + rho, b1 = b0 + run * elem - 1;
    int64_t l0 = b0 / L, l1 = b1 / L;
    if (cur0 >= 0 && l0 <= cur1) {
      cur1 = std::max(cur1, l1); // shares a line with the previous run(s)
    } else {
      if (cur0 >= 0)
        add(cur0, cur1);
      cur0 = l0;
      cur1 = l1;
    }
    for (int m = q - 1; m >= 0; --m) {
      if (++idx[m] < span[m])
        break;
      idx[m] = 0;
    }
  }
  if (cur0 >= 0)
    add(cur0, cur1);
  int64_t best = 0, cur = 0;
  for (int64_t s = 0; s < S; ++s) {
    cur += diff[s];
    best = std::max(best, cur);
  }
  return best + full;
}

} // namespace tss

#endif
