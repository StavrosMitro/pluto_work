/* Small independent-enumeration fixtures for capacity_footprint. */
#include "cache_footprint.h"
#include "math_support.h"
#include <cstdio>
#include <cstring>

static PlutoMatrix *matrix(PlutoContext *ctx, unsigned rows,
                           const std::vector<int64_t> &values) {
  PlutoMatrix *m = pluto_matrix_alloc(rows, 4, ctx);
  for (unsigned i = 0; i < rows; ++i)
    for (unsigned j = 0; j < 4; ++j)
      m->val[i][j] = values[4*i+j];
  return m;
}

int main(int argc, char **argv) {
  PlutoContext *context = pluto_context_alloc();
  context->options->data_element_size = 4;
  context->options->cache_size = 128;
  for (int inner : {8,16}) {
    PlutoConstraints *domain = pluto_constraints_alloc(6,4,context);
    domain->nrows = 6;
    for (unsigned d = 0; d < 3; ++d) {
      domain->val[2*d][d] = 1;
      domain->val[2*d+1][d] = -1;
      domain->val[2*d+1][3] = (d == 0 ? 4 : d == 1 ? 5 : inner)-1;
    }
    Stmt stmt = {};
    stmt.dim = stmt.dim_orig = 3;
    stmt.domain = domain;
    stmt.trans = matrix(context,3,{1,0,0,0, 0,1,0,0, 0,0,1,0});
    PlutoAccess x = {}, shifted_x = {}, g = {}, y = {}, o = {};
    x.name = shifted_x.name = const_cast<char *>("X");
    g.name = const_cast<char *>("G");
    y.name = const_cast<char *>("Y");
    o.name = const_cast<char *>("O");
    x.mat = matrix(context,2,{1,0,0,0, 0,2,1,0});
    shifted_x.mat = matrix(context,2,{1,0,0,0, 0,2,1,2});
    g.mat = matrix(context,1,{0,0,1,0});
    y.mat = matrix(context,1,{0,-1,-1,20});
    o.mat = matrix(context,2,{1,0,0,0, 0,1,0,0});
    // Repeated reads and a read+write to O must be counted as one array union.
    PlutoAccess *reads[] = {&x,&shifted_x,&g,&y,&o,&x};
    PlutoAccess *writes[] = {&o};
    stmt.reads = reads; stmt.nreads = 6;
    stmt.writes = writes; stmt.nwrites = 1;
    Stmt *statements[] = {&stmt};
    Ploop loop = {0,statements,1};
    Band band = {&loop,2,nullptr};
    PlutoProg prog = {};
    prog.context = context;
    if (argc > 1 && std::strcmp(argv[1],"reject") == 0) {
      context->options->cache_size = 4;
      pluto_capacity_checked_sizes(&band,&prog,{2,3});
      return 99; // Expected to exit with a capacity error instead.
    }
    uint64_t bytes = capacity_footprint(&band,&prog,{2,3},false);
    printf("UNIT inner=%d depth=0 bytes=%llu\n",inner,(unsigned long long)bytes);
    loop.depth = 1; band.width = 1;
    bytes = capacity_footprint(&band,&prog,{3},false);
    printf("UNIT inner=%d depth=1 bytes=%llu\n",inner,(unsigned long long)bytes);
    pluto_matrix_free(x.mat); pluto_matrix_free(shifted_x.mat);
    pluto_matrix_free(g.mat); pluto_matrix_free(y.mat); pluto_matrix_free(o.mat);
    pluto_matrix_free(stmt.trans); pluto_constraints_free(domain);
  }
  pluto_context_free(context);
  return 0;
}
