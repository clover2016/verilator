// -*- mode: C++; c-file-style: "cc-mode" -*-
//
// DESCRIPTION: Verilator: Verilog Test module
//
// This file ONLY is placed under the Creative Commons Public Domain.
// SPDX-FileCopyrightText: 2026 OpenAI
// SPDX-License-Identifier: CC0-1.0

#include <verilated.h>
#include <verilated_cov.h>

#include VM_PREFIX_INCLUDE

vluint64_t main_time = 0;

double sc_time_stamp() { return main_time; }

static void tick(VM_PREFIX* const topp, const int a, const int b, const int sample_now,
                 const int check) {
    topp->a = a;
    topp->b = b;
    topp->sample_now = sample_now;
    topp->check = check;

    topp->clk = 0;
    topp->eval();
    ++main_time;

    topp->clk = 1;
    topp->eval();
    ++main_time;

    topp->clk = 0;
    topp->eval();
    ++main_time;
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    VM_PREFIX* const topp = new VM_PREFIX;
    tick(topp, 0, 0, 1, 0);
    tick(topp, 0, 1, 1, 0);
    tick(topp, 1, 0, 1, 0);
    tick(topp, 1, 1, 1, 0);
    tick(topp, 1, 1, 0, 1);

    topp->final();

    Verilated::defaultContextp()->coveragep()->write(VL_STRINGIFY(TEST_OBJ_DIR) "/coverage.dat");

    VL_DO_DANGLING(delete topp, topp);
    return 0;
}