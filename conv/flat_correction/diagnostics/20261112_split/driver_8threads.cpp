// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
// Description:
// Top-level Verilator test-bench for Ara.

#include <fstream>
#include <iostream>

#include "verilated_toplevel.h"
#include "verilator_memutil.h"
#include "verilator_sim_ctrl.h"


#include "Vara_tb_verilator___024root.h"
#include "sim_ctrl_extension.h"
#include <cstdio>
class SlideObserver : public SimCtrlExtension {
 ara_tb_verilator *tb;
 public: explicit SlideObserver(ara_tb_verilator *p):tb(p){}
 void OnClock(unsigned long t) override {
  if(t==20000 || t==30000 || t==39999) {
   auto *r=tb->dut().rootp;
   fprintf(stderr,"SLDU t=%lu state=%u issue=%u commit=%u popc=%u spare=%u\n",t,unsigned(r->ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__state_q),unsigned(r->ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__issue_cnt_q),unsigned(r->ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__commit_cnt_q),unsigned(r->ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__i_p2_stride_gen__DOT__popc_q),unsigned(r->ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__i_p2_stride_gen__DOT__spare_stride_q));
  }
 }
};

int main(int argc, char **argv) {
  Verilated::threadContextp()->threads(8);
  // Create an instance of the DUT
  ara_tb_verilator *tb = new ara_tb_verilator;

  // Initialize lowRISC's verilator utilities
  VerilatorMemUtil memutil;
  VerilatorSimCtrl &simctrl = VerilatorSimCtrl::GetInstance();
  simctrl.SetTop(tb, &tb->clk_i, &tb->rst_ni,
                 VerilatorSimCtrlFlags::ResetPolarityNegative);

  // Initialize the DRAM
  MemAreaLoc l2_mem = {.base=0x80000000, .size=0x20000000}; //128mb
  memutil.RegisterMemoryArea(
                             "ram", "TOP.ara_tb_verilator.dut.i_ara_soc.i_dram", 64*NR_LANES/2, &l2_mem);
  simctrl.RegisterExtension(&memutil);
 SlideObserver observer(tb);simctrl.RegisterExtension(&observer);

  simctrl.SetInitialResetDelay(5);
  simctrl.SetResetDuration(5);

  bool exit_app = false;
  int ret_code = simctrl.ParseCommandArgs(argc, argv, exit_app);
  if (exit_app) {
    return ret_code;
  }

  std::cout << "Simulation of Ara" << std::endl
            << "=================" << std::endl
            << std::endl;

  simctrl.RunSimulation();

  return tb->dut().exit_o >> 1;
}
