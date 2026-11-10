// Unit test of tss::box_lines_per_set (src/tss_lines.h) against brute force.
//
//   g++ -O2 -std=c++17 -I../src test_lines.cpp -o test_lines && ./test_lines [cases] [seed]
//
// Random row-major arrays (rank 1-4, small extents, rows shorter and longer than
// a line), random boxes (spans <= extents), line sizes 16-128 B, 1-64 sets,
// element sizes 1-12 B, every possible start offset. Checks:
//   1. exact: the function equals the brute-force count of DISTINCT lines per set;
//   2. monotone: a box grown in any dimensions never gets a smaller count.
// The function used before the fix (each run counted on its own) is run on the
// same cases for comparison: it overcounts when runs share a line, and that is
// what broke monotonicity.
#include "tss_lines.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <numeric>
#include <random>
#include <set>

using V = std::vector<int64_t>;

static int64_t brute(const V &span, const V &ext, const V &stride, int64_t elem, int64_t rho,
                     int64_t L, int64_t S) {
  const int r = span.size();
  std::set<int64_t> lines;
  V idx(r, 0);
  while (true) {
    int64_t off = 0;
    for (int m = 0; m < r; ++m)
      off += idx[m] * stride[m];
    for (int64_t b = 0; b < elem; ++b) // every byte of the element
      lines.insert((rho + off * elem + b) / L);
    int m = r - 1;
    while (m >= 0 && ++idx[m] == std::min(span[m], ext[m]))
      idx[m--] = 0;
    if (m < 0)
      break;
  }
  std::map<int64_t, int64_t> per;
  int64_t best = 0;
  for (int64_t l : lines)
    best = std::max(best, ++per[l % S]);
  return best;
}

// The counting used before the fix: every run on its own.
static int64_t old_count(const V &span0, const V &ext, const V &stride, int64_t elem, int64_t rho,
                         int64_t L, int64_t S) {
  int r = span0.size();
  V span(r);
  for (int m = 0; m < r; ++m)
    span[m] = std::max<int64_t>(1, std::min(span0[m], ext[m]));
  int q = r - 1;
  int64_t run = span[r - 1];
  while (q > 0 && span[q] == ext[q]) {
    --q;
    run = span[q] * stride[q];
  }
  uint64_t nruns = 1;
  for (int m = 0; m < q; ++m)
    nruns *= span[m];
  V diff(S + 1, 0), idx(q, 0);
  int64_t full = 0;
  for (uint64_t k = 0; k < nruns; ++k) {
    int64_t start = 0;
    for (int m = 0; m < q; ++m)
      start += idx[m] * stride[m];
    int64_t b0 = start * elem + rho, b1 = b0 + run * elem - 1;
    int64_t l0 = b0 / L, n = b1 / L - l0 + 1;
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
    for (int m = q - 1; m >= 0; --m) {
      if (++idx[m] < span[m])
        break;
      idx[m] = 0;
    }
  }
  int64_t best = 0, cur = 0;
  for (int64_t s = 0; s < S; ++s) {
    cur += diff[s];
    best = std::max(best, cur);
  }
  return best + full;
}

int main(int argc, char **argv) {
  const long cases = argc > 1 ? atol(argv[1]) : 200000;
  std::mt19937_64 rng(argc > 2 ? atoll(argv[2]) : 20261107);
  auto pick = [&](std::initializer_list<int64_t> v) {
    return *(v.begin() + rng() % v.size());
  };
  long wrong = 0, nonmono = 0, old_wrong = 0, old_under = 0, old_nonmono = 0, checks = 0;
  for (long c = 0; c < cases; ++c) {
    int r = 1 + rng() % 4;
    V ext(r), stride(r, 1), span(r), big(r);
    for (int m = 0; m < r; ++m)
      ext[m] = pick({1, 2, 3, 4, 5, 6, 7, 9, 16, 17, 33});
    for (int m = r - 2; m >= 0; --m)
      stride[m] = stride[m + 1] * ext[m + 1];
    int64_t elem = pick({1, 2, 4, 8, 12});
    int64_t L = pick({16, 32, 64, 128});
    int64_t S = pick({1, 2, 3, 4, 8, 64});
    int64_t g = std::gcd(L, elem);
    int64_t rho = (int64_t)(rng() % (L / g)) * g;
    for (int m = 0; m < r; ++m) {
      span[m] = 1 + rng() % ext[m];
      big[m] = span[m] + rng() % (ext[m] - span[m] + 1);
    }
    bool ok = true;
    int64_t got = tss::box_lines_per_set(span, ext, stride, elem, rho, L, S, ok);
    int64_t gotbig = tss::box_lines_per_set(big, ext, stride, elem, rho, L, S, ok);
    int64_t want = brute(span, ext, stride, elem, rho, L, S);
    int64_t o = old_count(span, ext, stride, elem, rho, L, S);
    int64_t obig = old_count(big, ext, stride, elem, rho, L, S);
    ++checks;
    if (!ok || got != want) {
      if (++wrong <= 5)
        printf("WRONG: r=%d elem=%lld L=%lld S=%lld rho=%lld got=%lld want=%lld\n", r,
               (long long)elem, (long long)L, (long long)S, (long long)rho, (long long)got,
               (long long)want);
    }
    if (gotbig < got)
      ++nonmono;
    old_wrong += o != want;
    old_under += o < want;
    old_nonmono += obig < o;
  }
  printf("cases=%ld  new: wrong=%ld non-monotone=%ld   old (before the fix): differs from brute "
         "force=%ld (below it: %ld) non-monotone=%ld\n",
         checks, wrong, nonmono, old_wrong, old_under, old_nonmono);
  // The review's counterexample: float A[40][2], line 64 B, 64 sets.
  V ext2 = {40, 2}, str2 = {2, 1};
  bool ok = true;
  printf("A[40][2]: box 3x1 new=%lld old=%lld brute=%lld | box 4x2 new=%lld old=%lld brute=%lld\n",
         (long long)tss::box_lines_per_set({3, 1}, ext2, str2, 4, 0, 64, 64, ok),
         (long long)old_count({3, 1}, ext2, str2, 4, 0, 64, 64),
         (long long)brute({3, 1}, ext2, str2, 4, 0, 64, 64),
         (long long)tss::box_lines_per_set({4, 2}, ext2, str2, 4, 0, 64, 64, ok),
         (long long)old_count({4, 2}, ext2, str2, 4, 0, 64, 64),
         (long long)brute({4, 2}, ext2, str2, 4, 0, 64, 64));
  return wrong || nonmono ? 1 : 0;
}
