// Host-side counters only. This does not modify architectural simulator state.
// The generated config lists PCs of unmasked, unsegmented vector memory ops.
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <string>
#include <unordered_map>

struct conv_vector_memory_counters {
  struct counter { unsigned long long executions=0, elements=0; };
  std::unordered_map<reg_t,counter> pcs;
  reg_t first=std::numeric_limits<reg_t>::max(), last=0;
  conv_vector_memory_counters() {
    const char *path=std::getenv("CONV_SPIKE_VL_TRACE");
    if (!path) return;
    std::ifstream input(path);
    if (!input) { std::fprintf(stderr,"CONV_TRACE_CONFIG_ERROR\n"); std::abort(); }
    std::string line;
    while (std::getline(input,line)) {
      if (line.empty()) continue;
      reg_t pc=std::stoull(line,nullptr,16);
      pcs.emplace(pc,counter{});
      if (pc<first) first=pc;
      if (pc>last) last=pc;
    }
  }
  ~conv_vector_memory_counters() {
    for (const auto &entry:pcs)
      std::fprintf(stderr,"CONV_VECTOR_MEMORY %llx %llu %llu\n",
        (unsigned long long)entry.first,entry.second.executions,entry.second.elements);
  }
};

static inline void conv_trace_vector_memory(processor_t *p,reg_t pc) {
  static conv_vector_memory_counters counts;
  if (pc<counts.first || pc>counts.last) return;
  auto found=counts.pcs.find(pc);
  if (found==counts.pcs.end()) return;
  ++found->second.executions;
  found->second.elements+=p->VU.vl->read();
}
