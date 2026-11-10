connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/trace_code.bin} 0x4F000000 1896
mrd -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/trace_code.readback.bin} 0x4F000000 1896
mwr -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/dse_pluto_kernels.bin} 0x40223980 4764
mrd -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/dse_pluto_kernels.readback.bin} 0x40223980 4764
mwr -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/dse_gen_kernels.bin} 0x40222C28 852
mrd -force -bin -file {/home/stavros/pluto_work/conv/nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/dse_gen_kernels.readback.bin} 0x40222C28 852
disconnect
