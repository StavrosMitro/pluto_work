open_hw_manager
connect_hw_server
set t [lindex [get_hw_targets] 0]
open_hw_target $t
set_property PARAM.FREQUENCY 15000000 $t
set d [get_hw_devices xczu9_0]
current_hw_device $d
set_property PROGRAM.FILE {/home/stavros/pluto_work/artifacts/conv/fpga/bitstreams/cheshire_top_xilinx_L4_V2048_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_20261015.bit} $d
program_hw_devices $d
puts "PROGRAM_DONE"
close_hw_target
disconnect_hw_server
exit
