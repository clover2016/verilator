// DESCRIPTION: Verilator: Verilog Test module
//
// This file ONLY is placed under the Creative Commons Public Domain.
// SPDX-FileCopyrightText: 2026 OpenAI
// SPDX-License-Identifier: CC0-1.0

module t (
    input logic clk,
    input logic a,
    input logic b,
    input logic sample_now,
    input logic check
);

  covergroup cg with function sample(bit a_v, bit b_v);
    option.per_instance = 1;

    cpa: coverpoint a_v {
      bins zero = {0};
      bins one = {1};
    }

    cpb: coverpoint b_v {
      bins zero = {0};
      bins one = {1};
    }

    ab: cross cpa, cpb;
  endgroup

  cg cov = new;

  always @(posedge clk) begin
    if (sample_now) cov.sample(a, b);
    if (check) begin
      if (cov.cpa.get_inst_coverage() != 100.0) $stop;
      if (cov.cpb.get_inst_coverage() != 100.0) $stop;
      if (cov.ab.get_inst_coverage() != 100.0) $stop;
      if (cov.get_inst_coverage() != 100.0) $stop;
      $write("*-* All Finished *-*\n");
      $finish;
    end
  end

endmodule