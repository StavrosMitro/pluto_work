/* Private Pluto tile-size selection, v3.1 (2026-11-07). ~/pluto is not modified.
 *
 * Kept from Pluto (lib/tile_size_selection_model.cpp, ICS'21 model): the sizes
 * of the free band loops are proportional to their dimensional reuse (Pluto's
 * get_dimensional_reuse): T_d = clamp(round(gamma_d * k / 8), 1, N_d), one
 * scale k for the whole band. These sizes form "the family".
 *
 * Model of one tile, per array, all with ISL:
 *   - Bounding box: per array dimension, the largest extent of the elements
 *     touched by a window of the tile size placed at ANY offset, loops below
 *     the band over their whole range. A superset of what a tile touches
 *     (equal only when that set is a box).
 *   - Box start inside a cache line: the exact set of byte offsets over the
 *     tiles Pluto really generates (tile o of band dim d covers
 *     T_d*o <= phi_d <= T_d*o + T_d - 1; rows typed H_SCALAR are copied, as
 *     tile.c does; 42 for dimensions that are loops for no statement),
 *     clipped by the loop bounds. Constant offsets, lower bounds, skewed
 *     (transformed) accesses and partial tiles are all covered.
 *   - Lines per cache set: the box in the declared row-major layout (pet),
 *     set = (address / L) mod S. Array bases are assumed aligned to
 *     PLUTO_TSS_ALIGN bytes (default L, i.e. line aligned); with a smaller
 *     alignment every base offset that is a multiple of it is covered.
 *   - Fit: sum over arrays of the worst set <= W - reserve. Holds for any
 *     relative placement of line-aligned arrays.
 *   - Unknown layout (no declaration): the rows of the box may land anywhere,
 *     bound = rows * ceil(lines of one row at its worst offset / S).
 *
 * Search, per vector candidate (the vector loop whole, or multiples of
 * VLMAX, see select()): the largest member of the family that passes the
 * exact check. The exact check is not monotone in k (the start offsets depend
 * on T), so two monotone bounds are computed: a sufficient one (worst case
 * over every element offset) and a necessary one (best case over every
 * element offset). The answer lies between them, and every member in between
 * is checked exactly. Proof: README.md. Among candidates the least estimated
 * traffic wins, then tiles are balanced (same tile count, re-checked).
 *
 * Result per band: "[tss-v3] status=FIT|NO_FIT|EVAL ...". If the model cannot
 * be evaluated: "status=NOT_EVALUATED reason=..." and exit code 3.
 *
 * Environment. Defaults = L2/AXI64 bitstreams (2 MiB, 8 ways, 64 B lines);
 * L4/AXI128 bitstreams have 128 B lines: PLUTO_TSS_LINE=128.
 *   PLUTO_TSS_LINE=64 PLUTO_TSS_WAYS=8 PLUTO_TSS_RESERVE=1
 *   PLUTO_TSS_VLMAX=0 (elements; 0 = Pluto's vector tile constant, 512)
 *   PLUTO_TSS_ALIGN=L (guaranteed alignment of array bases, bytes; 4 = none
 *                      beyond the element, as in the current FC board ELFs)
 *   PLUTO_TSS_SCAN_CAP=20000 (exact checks per candidate before giving up)
 *   Tests: PLUTO_TSS_EVAL=t0,t1,..  PLUTO_TSS_GAMMA=g0,g1,..
 *          PLUTO_TSS_EXHAUSTIVE=1  PLUTO_TSS_IGNORE_PET=1
 * Cache size comes from --cache-size; element sizes from the declarations
 * (pet), else from --data-element-size.
 */
#ifndef PLUTO_PRIVATE_TSS_V3_H
#define PLUTO_PRIVATE_TSS_V3_H

#include "constraints.h"
#include "math_support.h"
#include "pluto/matrix.h"
#include "pluto/pluto.h"
#include "post_transform.h"
#include "program.h"
#include "tss_lines.h"
#include "isl/aff.h"
#include "isl/constraint.h"
#include "isl/ilp.h"
#include "isl/map.h"
#include "isl/point.h"
#include "isl/set.h"
#include "isl/space.h"
#include "isl/val.h"
#include "pet.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace tss {

/* The model cannot be evaluated: reported as status=NOT_EVALUATED. */
struct NotEvaluated {
  std::string why;
};

[[noreturn]] static void fail(const std::string &why) { throw NotEvaluated{why}; }

static const unsigned kScalarTile = 42; // Pluto's tile size for scalar dims

struct Params {
  uint64_t cache = 0;     // bytes, --cache-size
  int64_t line = 64;      // PLUTO_TSS_LINE
  int64_t ways = 8;       // PLUTO_TSS_WAYS (0: byte-capacity test)
  int64_t reserve = 1;    // PLUTO_TSS_RESERVE, ways left free
  int64_t vlmax = 0;      // PLUTO_TSS_VLMAX, elements (0: 512)
  int64_t align = 0;      // PLUTO_TSS_ALIGN, bytes (default: line)
  int64_t nsets = 0;
  int64_t default_elem = 4;
  int64_t scan_cap = 20000;
  bool exhaustive = false, ignore_pet = false;
  std::vector<std::vector<double>> eval; // per band, ';' separated
  std::vector<double> gamma;
};

static std::string env_str(const char *name) {
  const char *s = getenv(name);
  return s ? std::string(s) : std::string();
}

static int64_t env_int(const char *name, int64_t dflt) {
  std::string s = env_str(name);
  if (s.empty())
    return dflt;
  char *end = nullptr;
  long long v = strtoll(s.c_str(), &end, 10);
  if (*end)
    fail(std::string(name) + "=" + s + " is not an integer");
  return v;
}

static std::vector<double> parse_list(const char *name, const std::string &text) {
  std::vector<double> out;
  std::stringstream ss(text);
  std::string item;
  while (std::getline(ss, item, ',')) {
    char *end = nullptr;
    double v = strtod(item.c_str(), &end);
    if (item.empty() || *end)
      fail(std::string(name) + ": bad list item '" + item + "'");
    out.push_back(v);
  }
  return out;
}

static std::vector<double> env_list(const char *name) {
  return parse_list(name, env_str(name));
}

static Params get_params(PlutoProg *prog) {
  PlutoOptions *o = prog->context->options;
  Params p;
  p.cache = o->cache_size;
  p.default_elem = o->data_element_size ? o->data_element_size : 4;
  p.line = env_int("PLUTO_TSS_LINE", 64);
  p.ways = env_int("PLUTO_TSS_WAYS", 8);
  p.reserve = env_int("PLUTO_TSS_RESERVE", 1);
  p.vlmax = env_int("PLUTO_TSS_VLMAX", 0);
  p.scan_cap = env_int("PLUTO_TSS_SCAN_CAP", 20000);
  p.align = env_int("PLUTO_TSS_ALIGN", p.line);
  p.exhaustive = env_int("PLUTO_TSS_EXHAUSTIVE", 0) != 0;
  p.ignore_pet = env_int("PLUTO_TSS_IGNORE_PET", 0) != 0;
  {
    std::stringstream ss(env_str("PLUTO_TSS_EVAL"));
    std::string group;
    while (std::getline(ss, group, ';'))
      p.eval.push_back(parse_list("PLUTO_TSS_EVAL", group));
  }
  p.gamma = env_list("PLUTO_TSS_GAMMA");
  if (p.cache == 0 || p.line <= 0 || p.ways < 0 || p.reserve < 0 ||
      p.vlmax < 0 || p.scan_cap < 1 || p.align < 1)
    fail("cache size, line, ways, reserve, VLMAX and scan cap must be positive");
  if (p.ways > 0) {
    if (p.reserve >= p.ways)
      fail("PLUTO_TSS_RESERVE must be smaller than PLUTO_TSS_WAYS");
    if (p.cache % (uint64_t)(p.line * p.ways))
      fail("--cache-size must be a multiple of line * ways");
    p.nsets = (int64_t)(p.cache / (uint64_t)(p.line * p.ways));
  }
  return p;
}

/* ---------------- array layouts (declared extents, element size) -------- */

struct Layout {
  std::vector<int64_t> extent; // elements per dimension, row major
  int64_t elem = 0;            // bytes
  std::string source;          // "pet" or "unknown"
  bool known = false;          // declared layout found
};

static std::map<std::string, Layout> g_pet_layouts;
static bool g_pet_loaded = false;

/* Pluto drops array declarations; pet is linked into the binary anyway, so
 * the source named in .srcfilename (written by Pluto before tiling) is
 * re-read once to recover them. */
static void load_pet_layouts() {
  if (g_pet_loaded)
    return;
  g_pet_loaded = true;
  FILE *f = fopen(".srcfilename", "r");
  if (!f) {
    printf("[tss-v3] no .srcfilename: array layouts inferred from accesses\n");
    return;
  }
  char path[4096] = {0};
  bool got = fgets(path, sizeof path, f) != nullptr;
  fclose(f);
  if (!got)
    return;
  path[strcspn(path, "\r\n")] = 0;
  isl_ctx *ctx = isl_ctx_alloc_with_pet_options();
  pet_scop *scop = pet_scop_extract_from_C_source(ctx, path, nullptr);
  if (!scop) {
    printf("[tss-v3] pet could not read %s: layouts inferred from accesses\n",
           path);
    isl_ctx_free(ctx);
    return;
  }
  for (int i = 0; i < scop->n_array; ++i) {
    pet_array *a = scop->arrays[i];
    if (!a || !a->extent)
      continue;
    const char *name = isl_set_get_tuple_name(a->extent);
    if (!name)
      continue;
    int n = isl_set_dim(a->extent, isl_dim_set);
    Layout L;
    L.elem = a->element_size;
    L.source = "pet";
    L.known = true;
    bool ok = n >= 0;
    for (int d = 0; d < n && ok; ++d) {
      isl_val *v = isl_set_dim_max_val(isl_set_copy(a->extent), d);
      if (!v || isl_val_is_int(v) != isl_bool_true)
        ok = false;
      else
        L.extent.push_back(isl_val_get_num_si(v) + 1);
      isl_val_free(v);
    }
    if (ok && L.elem > 0)
      g_pet_layouts[name] = L;
  }
  pet_scop_free(scop);
  isl_ctx_free(ctx);
}

/* ---------------- ISL relations ------------------------------------------ */

static isl_constraint *affine_constraint(isl_basic_map *map, const int64_t *row,
                                         unsigned ndim, unsigned npar,
                                         unsigned out, int sign, int64_t extra,
                                         bool equality) {
  isl_local_space *space =
      isl_local_space_from_space(isl_basic_map_get_space(map));
  isl_constraint *c = equality ? isl_constraint_alloc_equality(space)
                               : isl_constraint_alloc_inequality(space);
  isl_ctx *ctx = isl_basic_map_get_ctx(map);
  for (unsigned i = 0; i < ndim; ++i)
    c = isl_constraint_set_coefficient_val(
        c, isl_dim_in, i, isl_val_int_from_si(ctx, sign * row[i]));
  for (unsigned i = 0; i < npar; ++i)
    c = isl_constraint_set_coefficient_val(
        c, isl_dim_param, i, isl_val_int_from_si(ctx, sign * row[ndim + i]));
  c = isl_constraint_set_coefficient_si(c, isl_dim_out, out, -sign);
  return isl_constraint_set_constant_val(
      c, isl_val_int_from_si(ctx, sign * row[ndim + npar] + extra));
}

/* x -> rows(x) of a (dim + npar + 1)-column matrix (an access function). */
static isl_map *access_map(isl_set *domain, const Stmt *stmt,
                           const PlutoMatrix *mat, unsigned npar) {
  isl_space *space = isl_space_from_domain(isl_set_get_space(domain));
  space = isl_space_add_dims(space, isl_dim_out, mat->nrows);
  isl_basic_map *map = isl_basic_map_universe(space);
  for (unsigned i = 0; i < mat->nrows; ++i)
    map = isl_basic_map_add_constraint(
        map, affine_constraint(map, mat->val[i], stmt->dim, npar, i, 1, 0, true));
  return isl_map_intersect_domain(isl_map_from_basic_map(map),
                                  isl_set_copy(domain));
}

static bool scalar_typed(const Stmt *stmt, unsigned row) {
  return stmt->hyp_types && row < stmt->trans->nrows &&
         stmt->hyp_types[row] == H_SCALAR;
}

/* x -> tile coordinates (depth + |T| of them). Rows above the band are fixed
 * (o_h = phi_h(x)). Band row d:
 *   aligned:  T_d*o <= phi_d(x) <= T_d*o + T_d - 1   (the tiles Pluto makes);
 *   !aligned: o <= phi_d(x) <= o + T_d - 1           (windows at any offset).
 * A row typed H_SCALAR for this statement is copied by Pluto's tiling
 * (tile.c): aligned, o_d = phi_d(x); !aligned, no constraint (the statement
 * joins every window: a superset). T holds 42 for dims that are loops for no
 * statement, as Pluto uses. */
static isl_map *schedule_map(isl_set *domain, const Stmt *stmt, unsigned npar,
                             unsigned depth, const std::vector<unsigned> &T,
                             bool aligned) {
  isl_ctx *ctx = isl_set_get_ctx(domain);
  const unsigned nout = depth + T.size();
  isl_space *space = isl_space_from_domain(isl_set_get_space(domain));
  space = isl_space_add_dims(space, isl_dim_out, nout);
  isl_basic_map *bm = isl_basic_map_universe(space);
  // sign * phi_row(x) - sign * coef * o_out + extra  (>= 0, or == 0)
  auto add = [&](unsigned row, unsigned out, int sign, int64_t coef,
                 int64_t extra, bool eq) {
    const int64_t *r = stmt->trans->val[row];
    isl_local_space *ls =
        isl_local_space_from_space(isl_basic_map_get_space(bm));
    isl_constraint *c = eq ? isl_constraint_alloc_equality(ls)
                           : isl_constraint_alloc_inequality(ls);
    for (unsigned j = 0; j < stmt->dim; ++j)
      c = isl_constraint_set_coefficient_val(
          c, isl_dim_in, j, isl_val_int_from_si(ctx, sign * r[j]));
    for (unsigned j = 0; j < npar; ++j)
      c = isl_constraint_set_coefficient_val(
          c, isl_dim_param, j, isl_val_int_from_si(ctx, sign * r[stmt->dim + j]));
    c = isl_constraint_set_coefficient_val(
        c, isl_dim_out, out, isl_val_int_from_si(ctx, -sign * coef));
    c = isl_constraint_set_constant_val(
        c, isl_val_int_from_si(ctx, sign * r[stmt->dim + npar] + extra));
    bm = isl_basic_map_add_constraint(bm, c);
  };
  for (unsigned i = 0; i < nout; ++i) {
    if (i < depth) {
      add(i, i, 1, 1, 0, true);
      continue;
    }
    if (scalar_typed(stmt, i)) {
      if (aligned)
        add(i, i, 1, 1, 0, true);
      continue;
    }
    const int64_t t = T[i - depth];
    const int64_t coef = aligned ? t : 1;
    add(i, i, 1, coef, 0, false);
    add(i, i, -1, coef, t - 1, false);
  }
  return isl_map_intersect_domain(isl_map_from_basic_map(bm),
                                  isl_set_copy(domain));
}

static isl_set *stmt_domain(const Stmt *stmt, unsigned npar, isl_ctx *ctx) {
  isl_set *domain = isl_set_from_pluto_constraints(stmt->domain, ctx);
  if (npar)
    domain =
        isl_set_move_dims(domain, isl_dim_param, 0, isl_dim_set, stmt->dim, npar);
  return isl_set_reset_tuple_id(domain);
}

/* Max of each coordinate of a set (parameters maximized too). */
static bool dim_max_all(isl_set *set, std::vector<int64_t> &out, bool plus_one) {
  int params = isl_set_dim(set, isl_dim_param);
  int rank = isl_set_dim(set, isl_dim_set);
  if (params > 0)
    set = isl_set_move_dims(set, isl_dim_set, rank, isl_dim_param, 0, params);
  out.clear();
  int empty = isl_set_is_empty(set);
  if (empty < 0) {
    isl_set_free(set);
    return false;
  }
  for (int d = 0; d < rank; ++d) {
    if (empty) {
      out.push_back(0);
      continue;
    }
    isl_val *v = isl_set_dim_max_val(isl_set_copy(set), d);
    if (!v || isl_val_is_int(v) != isl_bool_true) {
      isl_val_free(v);
      isl_set_free(set);
      return false;
    }
    out.push_back(isl_val_get_num_si(v) + (plus_one ? 1 : 0));
    isl_val_free(v);
  }
  isl_set_free(set);
  return true;
}

/* Min and max of each coordinate of a set (parameters free). */
static bool dim_bounds(isl_set *set, std::vector<int64_t> &lo,
                       std::vector<int64_t> &hi) {
  int params = isl_set_dim(set, isl_dim_param);
  int rank = isl_set_dim(set, isl_dim_set);
  if (params > 0)
    set = isl_set_move_dims(set, isl_dim_set, rank, isl_dim_param, 0, params);
  lo.assign(rank, 0);
  hi.assign(rank, -1);
  int empty = isl_set_is_empty(set);
  bool ok = empty >= 0;
  for (int d = 0; d < rank && ok && !empty; ++d) {
    isl_val *mn = isl_set_dim_min_val(isl_set_copy(set), d);
    isl_val *mx = isl_set_dim_max_val(isl_set_copy(set), d);
    if (!mn || !mx || isl_val_is_int(mn) != isl_bool_true ||
        isl_val_is_int(mx) != isl_bool_true)
      ok = false;
    else {
      lo[d] = isl_val_get_num_si(mn);
      hi[d] = isl_val_get_num_si(mx);
    }
    isl_val_free(mn);
    isl_val_free(mx);
  }
  isl_set_free(set);
  return ok;
}

typedef std::map<std::string, std::vector<int64_t>> Boxes;

/* Bounding box (span per array dimension) of what a window of sizes T at any
 * offset touches, for every array; reads and writes merged, offsets between
 * accesses included (A^-1;A deltas). Monotone in T: a window is contained in
 * the larger window at the same offset. */
static bool tile_boxes(Band *band, PlutoProg *prog,
                       const std::vector<unsigned> &T, Boxes &boxes) {
  isl_ctx *ctx = isl_ctx_alloc();
  unsigned depth = band->loop->depth, npar = prog->npar;
  std::map<std::string, isl_map *> acc;
  bool ok = true;
  for (unsigned s = 0; s < band->loop->nstmts && ok; ++s) {
    const Stmt *stmt = band->loop->stmts[s];
    if (stmt->trans->nrows < depth + T.size()) {
      ok = false;
      break;
    }
    isl_set *domain = stmt_domain(stmt, npar, ctx);
    isl_map *window = schedule_map(domain, stmt, npar, depth, T, false);
    for (int rw = 0; rw < 2 && ok; ++rw) {
      int count = rw ? stmt->nwrites : stmt->nreads;
      PlutoAccess **list = rw ? stmt->writes : stmt->reads;
      for (int a = 0; a < count && ok; ++a) {
        const PlutoAccess *pa = list[a];
        if (!pa->name || pa->mat->nrows == 0)
          continue; // scalars
        if (pa->mat->ncols != stmt->dim + npar + 1) {
          ok = false;
          break;
        }
        isl_map *rel = isl_map_apply_range(isl_map_reverse(isl_map_copy(window)),
                                           access_map(domain, stmt, pa->mat, npar));
        auto it = acc.find(pa->name);
        if (it == acc.end())
          acc[pa->name] = rel;
        else
          it->second = isl_map_union(it->second, rel);
        if (!acc[pa->name])
          ok = false;
      }
    }
    isl_map_free(window);
    isl_set_free(domain);
  }
  for (auto &e : acc) {
    if (!ok) {
      isl_map_free(e.second);
      continue;
    }
    isl_map *pairs =
        isl_map_apply_range(isl_map_reverse(isl_map_copy(e.second)), e.second);
    isl_set *deltas = isl_map_deltas(pairs);
    std::vector<int64_t> span;
    if (!deltas || !dim_max_all(deltas, span, true)) {
      ok = false;
      continue;
    }
    for (auto &v : span)
      v = std::max<int64_t>(v, 0);
    boxes[e.first] = span;
  }
  isl_ctx_free(ctx);
  return ok;
}

/* Whole-domain range of every array as accessed by the band. */
static bool access_ranges(Band *band, PlutoProg *prog, Boxes &lo, Boxes &hi) {
  isl_ctx *ctx = isl_ctx_alloc();
  unsigned npar = prog->npar;
  std::map<std::string, isl_set *> ranges;
  bool ok = true;
  for (unsigned s = 0; s < band->loop->nstmts; ++s) {
    const Stmt *stmt = band->loop->stmts[s];
    isl_set *domain = stmt_domain(stmt, npar, ctx);
    for (int rw = 0; rw < 2; ++rw) {
      int count = rw ? stmt->nwrites : stmt->nreads;
      PlutoAccess **list = rw ? stmt->writes : stmt->reads;
      for (int a = 0; a < count; ++a) {
        const PlutoAccess *pa = list[a];
        if (!pa->name || pa->mat->nrows == 0 ||
            pa->mat->ncols != stmt->dim + npar + 1)
          continue;
        isl_set *r = isl_map_range(access_map(domain, stmt, pa->mat, npar));
        r = isl_set_reset_tuple_id(r);
        auto it = ranges.find(pa->name);
        if (it == ranges.end())
          ranges[pa->name] = r;
        else
          it->second = isl_set_union(it->second, r);
      }
    }
    isl_set_free(domain);
  }
  for (auto &e : ranges) {
    std::vector<int64_t> l, h;
    if (!dim_bounds(e.second, l, h))
      ok = false;
    else {
      lo[e.first] = l;
      hi[e.first] = h;
    }
  }
  isl_ctx_free(ctx);
  return ok;
}

/* Range (max - min + 1) of each band schedule row over the band's statements. */
static std::vector<int64_t> band_extents(Band *band, PlutoProg *prog) {
  isl_ctx *ctx = isl_ctx_alloc();
  unsigned depth = band->loop->depth, W = band->width, npar = prog->npar;
  std::vector<int64_t> lo(W, INT64_MAX), hi(W, INT64_MIN);
  for (unsigned s = 0; s < band->loop->nstmts; ++s) {
    const Stmt *stmt = band->loop->stmts[s];
    isl_set *domain = stmt_domain(stmt, npar, ctx);
    for (unsigned d = 0; d < W; ++d) {
      if (depth + d >= stmt->trans->nrows ||
          pluto_is_hyperplane_scalar(stmt, depth + d))
        continue;
      isl_space *space = isl_space_from_domain(isl_set_get_space(domain));
      space = isl_space_add_dims(space, isl_dim_out, 1);
      isl_basic_map *bm = isl_basic_map_universe(space);
      bm = isl_basic_map_add_constraint(
          bm, affine_constraint(bm, stmt->trans->val[depth + d], stmt->dim,
                                npar, 0, 1, 0, true));
      isl_set *r = isl_map_range(isl_map_intersect_domain(
          isl_map_from_basic_map(bm), isl_set_copy(domain)));
      int params = isl_set_dim(r, isl_dim_param);
      if (params > 0)
        r = isl_set_move_dims(r, isl_dim_set, 1, isl_dim_param, 0, params);
      isl_val *mx = isl_set_dim_max_val(isl_set_copy(r), 0);
      isl_val *mn = isl_set_dim_min_val(r, 0);
      if (mx && mn && isl_val_is_int(mx) == isl_bool_true &&
          isl_val_is_int(mn) == isl_bool_true) {
        hi[d] = std::max<int64_t>(hi[d], isl_val_get_num_si(mx));
        lo[d] = std::min<int64_t>(lo[d], isl_val_get_num_si(mn));
      } else {
        hi[d] = INT64_MAX / 4;
        lo[d] = 0;
      }
      isl_val_free(mx);
      isl_val_free(mn);
    }
    isl_set_free(domain);
  }
  isl_ctx_free(ctx);
  std::vector<int64_t> n(W, 1);
  for (unsigned d = 0; d < W; ++d)
    if (hi[d] >= lo[d] && hi[d] != INT64_MIN)
      n[d] = std::min<int64_t>(hi[d] - lo[d] + 1, (int64_t)INT_MAX);
  return n;
}

/* ---------------- per-set occupancy of a box -------------------------------- */

struct ArrayInfo {
  Layout layout;
  std::vector<int64_t> stride; // elements
};

/* Largest number of distinct lines in one cache set for a box of spans span0
 * placed at byte offset rho of a line-aligned array (tss_lines.h). */
static int64_t max_lines_per_set(const std::vector<int64_t> &span0,
                                 const ArrayInfo &A, int64_t rho,
                                 const Params &P, bool &ok) {
  return box_lines_per_set(span0, A.layout.extent, A.stride, A.layout.elem, rho,
                           P.line, P.nsets, ok);
}

/* Array base not line aligned: the base itself may sit at any multiple of
 * PLUTO_TSS_ALIGN inside a line, which shifts every box start by it. */
static std::vector<int64_t> with_base_offsets(const std::vector<int64_t> &offs,
                                              const Params &P) {
  const int64_t g = std::gcd(P.align, P.line);
  if (g >= P.line)
    return offs;
  std::vector<int64_t> out;
  for (int64_t r : offs)
    for (int64_t b = 0; b < P.line; b += g)
      out.push_back((r + b) % P.line);
  std::sort(out.begin(), out.end());
  out.erase(std::unique(out.begin(), out.end()), out.end());
  return out;
}

/* Every byte offset inside a line at which an element can start: multiples
 * of gcd(L, elem, ALIGN). Superset of the offsets of any box start. */
static std::vector<int64_t> all_offsets(const ArrayInfo &A, const Params &P) {
  std::vector<int64_t> res;
  int64_t g = std::gcd(std::gcd(P.line, A.layout.elem), P.align);
  for (int64_t r = 0; r < P.line; r += g)
    res.push_back(r);
  return res;
}

/* Unknown layout: only the last subscript is known to be contiguous (C row
 * major). Each row of the box (one value of the other subscripts) may start at
 * any element offset and land on any set, so all rows may pile up on the same
 * sets: rows * ceil(lines of a row at its worst offset / S). Monotone in span. */
static int64_t lines_unknown(const std::vector<int64_t> &span0,
                             const ArrayInfo &A, const Params &P) {
  const int r = span0.size();
  if (r == 0)
    return 1;
  const std::vector<int64_t> &ext = A.layout.extent;
  const int64_t elem = A.layout.elem;
  int64_t run = std::max<int64_t>(1, std::min(span0[r - 1], ext[r - 1]));
  uint64_t rows = 1;
  for (int m = 0; m + 1 < r; ++m) {
    rows *= (uint64_t)std::max<int64_t>(1, std::min(span0[m], ext[m]));
    if (rows > (1ull << 40))
      return INT64_MAX / 4;
  }
  int64_t worst = 0;
  for (int64_t off : all_offsets(A, P))
    worst = std::max(worst, (off + run * elem - 1) / P.line + 1);
  int64_t per_row = (worst + P.nsets - 1) / P.nsets;
  return (int64_t)std::min<uint64_t>(rows * (uint64_t)per_row, INT64_MAX / 4);
}

/* ---------------- band context, start offsets, evaluation ----------------- */

typedef std::map<std::string, std::vector<int64_t>> Offsets;

struct Ctx {
  Params P;
  Band *band = nullptr;
  PlutoProg *prog = nullptr;
  unsigned depth = 0, width = 0;
  std::vector<int64_t> extent; // per band dim
  std::vector<bool> is_loop;   // band dim is a loop for some statement
  std::map<std::string, ArrayInfo> arrays;
  std::map<std::vector<unsigned>, Boxes> box_cache;
  std::map<std::vector<unsigned>, std::pair<bool, Offsets>> off_cache;
  int64_t n_boxes = 0, n_offsets = 0;
};

static isl_stat collect_point(isl_point *pnt, void *user) {
  auto *v = static_cast<std::vector<int64_t> *>(user);
  isl_val *x = isl_point_get_coordinate_val(pnt, isl_dim_set, 0);
  if (x)
    v->push_back(isl_val_get_num_si(x));
  isl_val_free(x);
  isl_point_free(pnt);
  return x ? isl_stat_ok : isl_stat_error;
}

/* Byte offsets, inside a line, at which the box of each (declared) array
 * starts in some tile Pluto generates with sizes T. The box start is the
 * per-dimension minimum of the elements the tile touches; its offset is
 * (elem * row-major index) mod L. Exact over all tiles (ISL): constant
 * offsets, lower bounds, transformed accesses and partial tiles included.
 * Returns false if ISL cannot compute it. */
static bool tile_offsets(const Ctx &C, const std::vector<unsigned> &T,
                         Offsets &out) {
  Band *band = C.band;
  isl_ctx *ctx = isl_ctx_alloc();
  const unsigned depth = band->loop->depth, npar = C.prog->npar;
  std::map<std::string, isl_map *> rel;
  bool ok = true;
  for (unsigned s = 0; s < band->loop->nstmts && ok; ++s) {
    const Stmt *stmt = band->loop->stmts[s];
    if (stmt->trans->nrows < depth + T.size()) {
      ok = false;
      break;
    }
    isl_set *domain = stmt_domain(stmt, npar, ctx);
    isl_map *tiles = schedule_map(domain, stmt, npar, depth, T, true);
    for (int rw = 0; rw < 2 && ok; ++rw) {
      int count = rw ? stmt->nwrites : stmt->nreads;
      PlutoAccess **list = rw ? stmt->writes : stmt->reads;
      for (int a = 0; a < count && ok; ++a) {
        const PlutoAccess *pa = list[a];
        if (!pa->name || pa->mat->nrows == 0)
          continue;
        auto it = C.arrays.find(pa->name);
        if (it == C.arrays.end() || !it->second.layout.known)
          continue;
        if (pa->mat->ncols != stmt->dim + npar + 1) {
          ok = false;
          break;
        }
        isl_map *r = isl_map_apply_range(isl_map_reverse(isl_map_copy(tiles)),
                                         access_map(domain, stmt, pa->mat, npar));
        auto jt = rel.find(pa->name);
        if (jt == rel.end())
          rel[pa->name] = r;
        else
          jt->second = isl_map_union(jt->second, r);
        if (!rel[pa->name])
          ok = false;
      }
    }
    isl_map_free(tiles);
    isl_set_free(domain);
  }
  for (auto &e : rel) {
    if (!ok) {
      isl_map_free(e.second);
      continue;
    }
    const ArrayInfo &A = C.arrays.at(e.first);
    const int M = A.layout.extent.size();
    isl_pw_aff *start = nullptr;
    for (int m = 0; m < M && ok; ++m) {
      isl_pw_aff *mn = isl_map_dim_min(isl_map_copy(e.second), m);
      if (!mn) {
        ok = false;
        break;
      }
      mn = isl_pw_aff_scale_val(
          mn, isl_val_int_from_si(ctx, A.stride[m] * A.layout.elem));
      start = start ? isl_pw_aff_add(start, mn) : mn;
    }
    isl_map_free(e.second);
    if (!ok || !start) {
      isl_pw_aff_free(start);
      ok = false;
      continue;
    }
    start = isl_pw_aff_mod_val(start, isl_val_int_from_si(ctx, C.P.line));
    isl_set *vals = isl_map_range(isl_map_from_pw_aff(start));
    if (vals && npar)
      vals = isl_set_project_out(vals, isl_dim_param, 0, npar);
    std::vector<int64_t> v;
    if (!vals || isl_set_foreach_point(vals, collect_point, &v) < 0)
      ok = false;
    isl_set_free(vals);
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    if (v.empty() || v.front() < 0 || v.back() >= C.P.line)
      ok = false;
    out[e.first] = v;
  }
  isl_ctx_free(ctx);
  return ok;
}

static const Boxes &spans_of(Ctx &C, const std::vector<unsigned> &T) {
  auto it = C.box_cache.find(T);
  if (it != C.box_cache.end())
    return it->second;
  Boxes b;
  if (!tile_boxes(C.band, C.prog, T, b))
    fail("tile footprint (bounding box) could not be computed with ISL");
  ++C.n_boxes;
  return C.box_cache[T] = b;
}

static const std::pair<bool, Offsets> &offsets_of(Ctx &C,
                                                  const std::vector<unsigned> &T) {
  auto it = C.off_cache.find(T);
  if (it != C.off_cache.end())
    return it->second;
  Offsets o;
  bool ok = tile_offsets(C, T, o);
  ++C.n_offsets;
  return C.off_cache[T] = std::make_pair(ok, o);
}

/* EXACT: offsets of the real tile starts. SUF: worst over every element
 * offset (>= EXACT). NEC: best over every element offset (<= EXACT). */
enum Mode { EXACT, SUF, NEC };

struct ArrayEval {
  std::string name;
  std::vector<int64_t> span, offsets;
  uint64_t bytes = 0;
  int64_t lines = 0; // worst set
  bool known = true, fallback = false;
};

struct Eval {
  bool fits = false;
  uint64_t bytes = 0;
  int64_t lines = 0; // sum over arrays of the worst set
  std::vector<ArrayEval> arrays;
};

static Eval evaluate(Ctx &C, const std::vector<unsigned> &T, Mode mode) {
  const Boxes &boxes = spans_of(C, T);
  const std::pair<bool, Offsets> *off = nullptr;
  if (mode == EXACT && C.P.ways > 0)
    off = &offsets_of(C, T);
  Eval E;
  for (auto &b : boxes) {
    auto it = C.arrays.find(b.first);
    if (it == C.arrays.end() || it->second.layout.extent.size() != b.second.size())
      fail("box of " + b.first + " does not match the array rank");
    const ArrayInfo &A = it->second;
    ArrayEval a;
    a.name = b.first;
    a.span = b.second;
    a.known = A.layout.known;
    uint64_t elems = 1;
    for (unsigned m = 0; m < b.second.size(); ++m)
      elems *= (uint64_t)std::max<int64_t>(
          1, std::min(b.second[m], A.layout.extent[m]));
    a.bytes = elems * (uint64_t)A.layout.elem;
    if (C.P.ways > 0) {
      if (!A.layout.known) {
        a.lines = lines_unknown(b.second, A, C.P);
      } else {
        std::vector<int64_t> offs;
        if (mode == EXACT) {
          auto jt = off->second.find(b.first);
          if (off->first && jt != off->second.end())
            offs = with_base_offsets(jt->second, C.P);
          else {
            offs = all_offsets(A, C.P);
            a.fallback = true;
          }
        } else
          offs = all_offsets(A, C.P);
        int64_t best = INT64_MAX, worst = 0;
        for (int64_t r : offs) {
          bool ok = true;
          int64_t n = max_lines_per_set(b.second, A, r, C.P, ok);
          if (!ok)
            fail("box of " + b.first + " has too many rows to count");
          best = std::min(best, n);
          worst = std::max(worst, n);
        }
        a.lines = mode == NEC ? best : worst;
        if (mode == EXACT)
          a.offsets = offs;
      }
    }
    E.bytes += a.bytes;
    E.lines += a.lines;
    E.arrays.push_back(a);
  }
  E.fits = C.P.ways > 0 ? E.lines <= C.P.ways - C.P.reserve
                        : E.bytes <= C.P.cache;
  return E;
}

static Ctx make_ctx(Band *band, PlutoProg *prog) {
  Ctx C;
  C.P = get_params(prog);
  C.band = band;
  C.prog = prog;
  C.depth = band->loop->depth;
  C.width = band->width;
  C.extent = band_extents(band, prog);
  C.is_loop.assign(C.width, false);
  for (unsigned d = 0; d < C.width; ++d)
    for (unsigned s = 0; s < band->loop->nstmts; ++s)
      if (pluto_is_hyperplane_loop(band->loop->stmts[s], C.depth + d))
        C.is_loop[d] = true;
  if (!C.P.ignore_pet)
    load_pet_layouts();
  Boxes lo, hi;
  if (!access_ranges(band, prog, lo, hi))
    fail("cannot bound the arrays accessed by the band");
  for (auto &e : hi) {
    const std::vector<int64_t> &l = lo[e.first], &h = e.second;
    ArrayInfo A;
    auto it = g_pet_layouts.find(e.first);
    if (!C.P.ignore_pet && it != g_pet_layouts.end() &&
        it->second.extent.size() == h.size()) {
      A.layout = it->second;
      for (unsigned m = 0; m < h.size(); ++m)
        if (h[m] >= A.layout.extent[m] || l[m] < 0)
          fail("an access to " + e.first + " leaves the declared array extent");
    } else {
      // Only the accessed range is known; it is not taken as the layout.
      for (unsigned m = 0; m < h.size(); ++m)
        A.layout.extent.push_back(std::max<int64_t>(1, h[m] - std::min<int64_t>(0, l[m]) + 1));
      A.layout.elem = C.P.default_elem;
      A.layout.source = "unknown";
      A.layout.known = false;
    }
    int r = A.layout.extent.size();
    A.stride.assign(r, 1);
    for (int m = r - 2; m >= 0; --m)
      A.stride[m] = A.stride[m + 1] * A.layout.extent[m + 1];
    C.arrays[e.first] = A;
  }
  return C;
}

static double tiles(const Ctx &C, const std::vector<unsigned> &T) {
  double n = 1;
  for (unsigned d = 0; d < C.width; ++d)
    if (C.is_loop[d])
      n *= std::ceil((double)C.extent[d] / std::max(1u, T[d]));
  return n;
}

template <class V> static std::string join(const V &v) {
  std::string s;
  for (size_t i = 0; i < v.size(); ++i)
    s += (i ? "," : "") + std::to_string(v[i]);
  return s;
}

static void report(const char *tag, const Ctx &C, const std::vector<unsigned> &T,
                   const Eval &E) {
  printf("[tss-v3] %-9s sizes=%s", tag, join(T).c_str());
  if (C.P.ways > 0)
    printf(" lines=%lld/%lld", (long long)E.lines,
           (long long)(C.P.ways - C.P.reserve));
  printf(" bytes=%llu tiles=%.0f %s\n", (unsigned long long)E.bytes, tiles(C, T),
         E.fits ? "FITS" : "DOES-NOT-FIT");
  for (auto &a : E.arrays) {
    printf("[tss-v3]     %s span=[%s] bytes=%llu", a.name.c_str(),
           join(a.span).c_str(), (unsigned long long)a.bytes);
    if (C.P.ways > 0) {
      printf(" lines/set=%lld", (long long)a.lines);
      if (!a.known)
        printf(" layout=unknown(conservative)");
      else if (a.fallback)
        printf(" offsets=all(fallback)");
      else if (!a.offsets.empty())
        printf(" offsets=%s", join(a.offsets).c_str());
    }
    printf("\n");
  }
}

/* ---------------- search ------------------------------------------------------ */

/* Largest k in [lo, hi] with p(k), given p(lo) and p monotone (true, then
 * false). */
template <class F> static int64_t last_true(int64_t lo, int64_t hi, F p) {
  if (p(hi))
    return hi;
  while (hi - lo > 1) {
    int64_t mid = lo + (hi - lo) / 2;
    if (p(mid))
      lo = mid;
    else
      hi = mid;
  }
  return lo;
}

typedef std::function<std::vector<unsigned>(int64_t)> Family;

struct Found {
  bool found = false;    // a member passes the exact check
  bool complete = true;  // every member that could pass was checked
  int64_t k = -1, kL = -1, kU = -1, checks = 0;
  std::vector<unsigned> T;
  Eval E;
};

/* Largest k in [0, K] whose member passes the exact check.
 * NEC(k) and SUF(k) are monotone in k and SUF => EXACT => NEC, so the answer
 * is in [kL, kU]; members in (kL, kU] are checked exactly from the top. */
static Found search_family(Ctx &C, const Family &T_of, int64_t K) {
  Found F;
  auto fits = [&](int64_t k, Mode m) { return evaluate(C, T_of(k), m).fits; };
  if (!fits(0, NEC))
    return F; // no member can pass: proven
  F.kU = last_true(0, K, [&](int64_t k) { return fits(k, NEC); });
  F.kL = fits(0, SUF) ? last_true(0, F.kU, [&](int64_t k) { return fits(k, SUF); })
                      : -1;
  std::vector<unsigned> prev;
  for (int64_t k = F.kU; k > F.kL; --k) {
    std::vector<unsigned> T = T_of(k);
    if (T == prev)
      continue;
    prev = T;
    if (F.checks >= C.P.scan_cap) {
      F.complete = false;
      break;
    }
    ++F.checks;
    Eval E = evaluate(C, T, EXACT);
    if (E.fits) {
      F.found = true;
      F.k = k;
      F.T = T;
      F.E = E;
      return F;
    }
  }
  if (F.kL >= 0) {
    F.T = T_of(F.kL);
    F.E = evaluate(C, F.T, EXACT);
    if (!F.E.fits)
      fail("internal: sufficient bound holds but the exact check fails");
    F.found = true;
    F.k = F.kL;
  }
  return F;
}

/* PLUTO_TSS_EXHAUSTIVE: check every member exactly and compare. */
static void exhaustive_check(Ctx &C, const Family &T_of, int64_t K,
                             const Found &F, const std::string &label) {
  int64_t members = 0, fitting = 0;
  bool seen_fail = false, monotone = true;
  std::vector<unsigned> prev, largest;
  for (int64_t k = 0; k <= K; ++k) {
    std::vector<unsigned> T = T_of(k);
    if (T == prev)
      continue;
    prev = T;
    if (++members > 200000) {
      printf("[tss-v3]   exhaustive %s: more than 200000 members, not run\n",
             label.c_str());
      return;
    }
    if (evaluate(C, T, EXACT).fits) {
      ++fitting;
      largest = T;
      if (seen_fail)
        monotone = false;
    } else
      seen_fail = true;
  }
  bool match = (largest.empty() && !F.found) ||
               (!largest.empty() && F.found && largest == F.T);
  // What a plain binary search on the exact check returns (the code before
  // the fix): it assumes the check is monotone in k.
  std::string binary = "none";
  if (evaluate(C, T_of(0), EXACT).fits) {
    int64_t lo = 0, hi = K + 1;
    if (evaluate(C, T_of(hi - 1), EXACT).fits)
      lo = hi - 1;
    else
      while (hi - lo > 1) {
        int64_t mid = lo + (hi - lo) / 2;
        if (evaluate(C, T_of(mid), EXACT).fits)
          lo = mid;
        else
          hi = mid;
      }
    binary = join(T_of(lo));
  }
  printf("[tss-v3]   exhaustive %s: members=%lld fitting=%lld monotone=%s "
         "largest=%s search=%s binary=%s => %s\n",
         label.c_str(), (long long)members, (long long)fitting,
         monotone ? "yes" : "no", largest.empty() ? "none" : join(largest).c_str(),
         F.found ? join(F.T).c_str() : "none", binary.c_str(),
         !F.complete ? "INCOMPLETE" : match ? "MATCH" : "MISMATCH");
}

/* vector_mask: band dims that intra-tile optimization will make innermost.
 * fixed[d] > 0: size imposed by the --parallel heuristics. */
static std::vector<unsigned>
select_impl(Band *band, PlutoProg *prog, const std::vector<float> &dimReuse,
            const std::vector<bool> &vector_mask, const std::vector<int> &fixed,
            const std::vector<unsigned> &legacy) {
  static unsigned band_index = 0; // bands are processed in order
  const unsigned this_band = band_index++;
  Ctx C = make_ctx(band, prog);
  const unsigned W = C.width;

  printf("[tss-v3] band depth=%u width=%u stmts=", C.depth, W);
  for (unsigned s = 0; s < band->loop->nstmts; ++s)
    printf("%sS%d", s ? "," : "", band->loop->stmts[s]->id + 1);
  printf(", cache %llu B", (unsigned long long)C.P.cache);
  if (C.P.ways > 0)
    printf(", line %lld B, %lld ways, %lld sets, budget %lld lines/set",
           (long long)C.P.line, (long long)C.P.ways, (long long)C.P.nsets,
           (long long)(C.P.ways - C.P.reserve));
  else
    printf(", byte-capacity test");
  printf("\n");
  if (C.P.ways > 0)
    printf("[tss-v3]   array bases assumed aligned to %lld B%s\n", (long long)C.P.align,
           C.P.align >= C.P.line
               ? " (line aligned): true only if the build aligns them, e.g. "
                 "__attribute__((aligned(128))); otherwise use PLUTO_TSS_ALIGN=4"
               : ": every such base offset covered");
  for (auto &a : C.arrays) {
    printf("[tss-v3]   array %s[%s] %lld B/elem", a.first.c_str(),
           join(a.second.layout.extent).c_str(), (long long)a.second.layout.elem);
    if (a.second.layout.known)
      printf(", declared layout (pet)\n");
    else
      printf(", layout UNKNOWN (accessed range shown): conservative bound, "
             "element size assumed = --data-element-size\n");
  }
  int vdim = -1;
  for (unsigned d = 0; d < W; ++d) {
    printf("[tss-v3]   d%u: %s extent=%lld reuse=%g%s%s\n", d,
           C.is_loop[d] ? "loop" : "scalar", (long long)C.extent[d],
           d < dimReuse.size() ? dimReuse[d] : 0.0f,
           vector_mask[d] ? " VECTOR" : "",
           fixed[d] > 0 ? " (parallel heuristic)" : "");
    if (vector_mask[d] && C.is_loop[d] && vdim < 0)
      vdim = d;
  }

  if (!C.P.eval.empty()) {
    if (this_band >= C.P.eval.size() || C.P.eval[this_band].size() != W)
      fail("PLUTO_TSS_EVAL needs one size per band dimension, bands separated by ';'");
    const std::vector<double> &ev = C.P.eval[this_band];
    std::vector<unsigned> T(W);
    for (unsigned d = 0; d < W; ++d)
      T[d] = C.is_loop[d] ? (unsigned)std::max(1.0, ev[d]) : kScalarTile;
    Eval E = evaluate(C, T, EXACT);
    report("eval", C, T, E);
    printf("[tss-v3] status=EVAL sizes=%s lines=%lld/%lld fits=%s\n",
           join(T).c_str(), (long long)E.lines,
           (long long)(C.P.ways - C.P.reserve), E.fits ? "yes" : "no");
    return T;
  }

  if (!legacy.empty()) {
    std::vector<unsigned> L(W);
    for (unsigned d = 0; d < W; ++d)
      L[d] = C.is_loop[d] ? std::max(1u, legacy[d]) : kScalarTile;
    try {
      report("legacy", C, L, evaluate(C, L, EXACT));
    } catch (const NotEvaluated &e) {
      printf("[tss-v3] legacy    sizes=%s not evaluated: %s\n", join(L).c_str(),
             e.why.c_str());
    }
  }

  // Free dims: proportional to dimensional reuse (Pluto's heuristic).
  if (!C.P.gamma.empty() && C.P.gamma.size() != W)
    fail("PLUTO_TSS_GAMMA needs one value per band dimension");
  std::vector<double> reuse(W, 0.0);
  for (unsigned d = 0; d < W; ++d)
    reuse[d] = !C.P.gamma.empty() ? C.P.gamma[d]
                                  : (d < dimReuse.size() ? dimReuse[d] : 0.0);
  std::vector<double> gamma(W, 0.0);
  bool anypos = false;
  for (unsigned d = 0; d < W; ++d)
    if (C.is_loop[d] && !vector_mask[d] && fixed[d] <= 0 && reuse[d] > 0)
      anypos = true;
  double kmax = 0;
  for (unsigned d = 0; d < W; ++d) {
    if (!C.is_loop[d] || vector_mask[d] || fixed[d] > 0)
      continue;
    gamma[d] = anypos ? reuse[d] : 1.0;
    if (gamma[d] > 0)
      kmax = std::max(kmax, 8.0 * C.extent[d] / gamma[d]);
  }
  const int64_t K = (int64_t)std::ceil(kmax);
  const int64_t V = C.P.vlmax > 0 ? C.P.vlmax : 512;

  auto make = [&](int64_t k8, const std::vector<unsigned> &tv) {
    std::vector<unsigned> T(W, 1);
    for (unsigned d = 0; d < W; ++d) {
      if (!C.is_loop[d])
        T[d] = kScalarTile;
      else if (vector_mask[d])
        T[d] = tv[d];
      else if (fixed[d] > 0)
        T[d] = (unsigned)std::min<int64_t>(fixed[d], C.extent[d]);
      else if (gamma[d] <= 0)
        T[d] = 1;
      else
        T[d] = (unsigned)std::max<int64_t>(
            1, std::min<int64_t>((int64_t)std::floor(gamma[d] * k8 / 8.0 + 0.5),
                                 C.extent[d]));
    }
    return T;
  };

  // Vector-loop candidates: whole loop, else multiples of VLMAX. The
  // optimization is limited to these candidates.
  std::vector<unsigned> base(W, 1);
  for (unsigned d = 0; d < W; ++d)
    if (vector_mask[d])
      base[d] = (unsigned)C.extent[d];
  std::vector<std::vector<unsigned>> cands;
  cands.push_back(base);
  if (vdim >= 0 && C.extent[vdim] > V) {
    int64_t N = C.extent[vdim];
    std::vector<int64_t> sizes;
    int64_t below = ((N - 1) / V) * V;
    if (below >= V)
      sizes.push_back(below);
    for (int64_t s = V; s < below; s *= 2)
      sizes.push_back(s);
    std::sort(sizes.rbegin(), sizes.rend());
    sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
    for (int64_t s : sizes) {
      std::vector<unsigned> c = base;
      c[vdim] = (unsigned)s;
      cands.push_back(c);
    }
  }
  printf("[tss-v3]   family: T_d = clamp(round(gamma_d*k/8), 1, extent), k = 0..%lld;"
         " vector candidates:", (long long)K);
  for (auto &tv : cands)
    printf(" %s", vdim >= 0 ? std::to_string(tv[vdim]).c_str() : "-");
  printf("\n");

  int best = -1;
  Found bestF;
  double best_traffic = 0;
  bool all_complete = true;
  for (unsigned c = 0; c < cands.size(); ++c) {
    const std::vector<unsigned> tv = cands[c];
    const std::string label =
        "vector=" + (vdim >= 0 ? std::to_string(tv[vdim]) : std::string("-"));
    Family T_of = [&, tv](int64_t k) { return make(k, tv); };
    Found F = search_family(C, T_of, K);
    if (!F.complete)
      all_complete = false;
    printf("[tss-v3]   %s: bounds k<=%lld (necessary), k<=%lld (sufficient), "
           "exact checks=%lld: ",
           label.c_str(), (long long)F.kU, (long long)F.kL, (long long)F.checks);
    if (F.found) {
      double traffic = tiles(C, F.T) * (double)F.E.bytes;
      printf("largest passing k=%lld sizes=%s lines=%lld (%s) traffic=%.4g B\n",
             (long long)F.k, join(F.T).c_str(), (long long)F.E.lines,
             F.complete ? "largest in family: proven" : "scan capped: not proven",
             traffic);
      if (best < 0 || traffic < best_traffic * 0.999) {
        best = c;
        bestF = F;
        best_traffic = traffic;
      }
    } else
      printf("no member passes (%s)\n", F.complete ? "proven" : "search incomplete");
    if (C.P.exhaustive)
      exhaustive_check(C, T_of, K, F, label);
  }

  if (best < 0) {
    std::vector<unsigned> tv = base;
    if (vdim >= 0)
      tv[vdim] = (unsigned)std::min<int64_t>(V, C.extent[vdim]);
    std::vector<unsigned> T = make(0, tv);
    Eval E = evaluate(C, T, EXACT);
    report("final", C, T, E);
    printf("[tss-v3] status=NO_FIT sizes=%s lines=%lld/%lld search=%s "
           "(fallback tile: does NOT pass the check)\n",
           join(T).c_str(), (long long)E.lines,
           (long long)(C.P.ways - C.P.reserve),
           all_complete ? "complete" : "incomplete");
    printf("[tss-v3] model evaluations: boxes=%lld offsets=%lld\n",
           (long long)C.n_boxes, (long long)C.n_offsets);
    return T;
  }

  // Equal tiles with the same tile count; re-checked, reverted if it fails.
  std::vector<unsigned> T = bestF.T;
  for (unsigned d = 0; d < W; ++d) {
    if (!C.is_loop[d] || vector_mask[d] || fixed[d] > 0 || T[d] < 1)
      continue;
    int64_t n = (C.extent[d] + T[d] - 1) / T[d];
    T[d] = (unsigned)((C.extent[d] + n - 1) / n);
    if (prog->context->options->unrolljam && prog->context->options->ufactor > 1 &&
        T[d] >= (unsigned)prog->context->options->ufactor)
      T[d] -= T[d] % prog->context->options->ufactor;
  }
  Eval E = evaluate(C, T, EXACT);
  bool balanced = T != bestF.T;
  if (!E.fits) {
    printf("[tss-v3]   balanced sizes %s do not pass: kept %s\n", join(T).c_str(),
           join(bestF.T).c_str());
    T = bestF.T;
    E = bestF.E;
    balanced = false;
  }
  report("final", C, T, E);
  printf("[tss-v3] status=FIT sizes=%s lines=%lld/%lld %s largest-member=%s (%s)%s\n",
         join(T).c_str(), (long long)E.lines, (long long)(C.P.ways - C.P.reserve),
         ("vector-candidate=" + (vdim >= 0 ? std::to_string(cands[best][vdim])
                                           : std::string("-"))).c_str(),
         join(bestF.T).c_str(), bestF.complete ? "proven" : "not proven",
         balanced ? " balanced" : "");
  printf("[tss-v3] model evaluations: boxes=%lld offsets=%lld\n",
         (long long)C.n_boxes, (long long)C.n_offsets);
  return T;
}

static std::vector<unsigned>
select(Band *band, PlutoProg *prog, const std::vector<float> &dimReuse,
       const std::vector<bool> &vector_mask, const std::vector<int> &fixed,
       const std::vector<unsigned> &legacy) {
  try {
    return select_impl(band, prog, dimReuse, vector_mask, fixed, legacy);
  } catch (const NotEvaluated &e) {
    printf("[tss-v3] status=NOT_EVALUATED reason=%s\n", e.why.c_str());
    fflush(stdout);
    fprintf(stderr, "[tss-v3] status=NOT_EVALUATED reason=%s\n", e.why.c_str());
    exit(3);
  }
}

} // namespace tss

#endif
