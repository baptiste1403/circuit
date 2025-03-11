#ifndef CONTROLER_H
#define CONTROLER_H

#include "circuit.h"
#include "gates.h"
#include "memory.h"
#include "misc.h"

wire_id_t stepper_unit(wire_id_t not_clock, wire_id_t clock, wire_id_t in) {
    return bit_memory(bit_memory(in, not_clock), clock);
}

wire_id_t* stepper(wire_id_t clock, wire_id_t reset) {
    wire_id_t* steps = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 7, sizeof(wire_id_t));

    wire_id_t clk = or_gate(reset, clock);
    wire_id_t not_clk = or_gate(reset, not_gate(clock));

    wire_id_t stepper_u1 = stepper_unit(not_clk, clk, not_gate(reset));
    steps[0] = or_gate(reset, not_gate(stepper_u1));
    wire_id_t stepper_u2 = stepper_unit(not_clk, clk, stepper_u1);
    steps[1] = and_gate(stepper_u1, not_gate(stepper_u2));
    wire_id_t stepper_u3 = stepper_unit(not_clk, clk, stepper_u2);
    steps[2] = and_gate(stepper_u2, not_gate(stepper_u3));
    wire_id_t stepper_u4 = stepper_unit(not_clk, clk, stepper_u3);
    steps[3] = and_gate(stepper_u3, not_gate(stepper_u4));
    wire_id_t stepper_u5 = stepper_unit(not_clk, clk, stepper_u4);
    steps[4] = and_gate(stepper_u4, not_gate(stepper_u5));
    wire_id_t stepper_u6 = stepper_unit(not_clk, clk, stepper_u5);
    steps[5] = and_gate(stepper_u5, not_gate(stepper_u6));
    steps[6] = stepper_u6;
    return steps;
}

void control_unit(wire_id_t clock, wire_id_t clock_set, wire_id_t clock_enable, wire_id_t ir[BUS_WIDTH],
                  wire_id_t* e_bus_1, wire_id_t* e_IAR, wire_id_t* e_RAM, wire_id_t* e_ACC, wire_id_t* e_R0, wire_id_t* e_R1, wire_id_t* e_R2, wire_id_t* e_R3,
                  wire_id_t* s_MAR, wire_id_t* s_IAR, wire_id_t* s_IR, wire_id_t* s_ACC, wire_id_t* s_RAM, wire_id_t* s_TMP, wire_id_t* s_R0, wire_id_t* s_R1, wire_id_t* s_R2, wire_id_t* s_R3,
                  wire_id_t** ALU_ops) {
    *e_bus_1 = NO_WIRE;
    *e_IAR = NO_WIRE;
    *e_RAM = NO_WIRE;
    *e_ACC = NO_WIRE;
    *e_R0 = NO_WIRE;
    *e_R1 = NO_WIRE;
    *e_R2 = NO_WIRE;
    *e_R3 = NO_WIRE;
    *s_MAR = NO_WIRE;
    *s_IAR = NO_WIRE;
    *s_IR = NO_WIRE;
    *s_ACC = NO_WIRE;
    *s_RAM = NO_WIRE;
    *s_TMP = NO_WIRE;
    *s_R0 = NO_WIRE;
    *s_R1 = NO_WIRE;
    *s_R2 = NO_WIRE;
    *s_R3 = NO_WIRE;
    *ALU_ops = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 3, sizeof(wire_id_t));
    (*ALU_ops)[0] = NO_WIRE;
    (*ALU_ops)[1] = NO_WIRE;
    (*ALU_ops)[2] = NO_WIRE;
    
    wire_id_t reset = new_pin();
    wire_id_t* steps = stepper(clock, reset);
    connect_wires(steps[6], reset);
    // IR load step 1
    *e_bus_1 = steps[0];
    *e_IAR = and_gate(clock_enable, steps[0]);
    *s_MAR = and_gate(clock_set, steps[0]);
    // IR load step 2
    *e_RAM = and_gate(clock_enable, steps[1]);
    *s_IR = and_gate(clock_set, steps[1]);
    // IR load step 3
    *e_ACC = and_gate(clock_enable, steps[2]);
    *s_IAR = and_gate(clock_set, steps[2]);

    // -------------------------- ALU INSTRUCTION ---------------------------

    wire_id_t e_regA_alu;
    wire_id_t e_regB_alu;
    wire_id_t s_regB_alu;
    wire_id_t s_tmp_alu;
    wire_id_t s_acc_alu;
    wire_id_t e_acc_alu;

    // ALU step 4
    e_regB_alu = and_gate(steps[3], ir[0]);
    s_tmp_alu = e_regB_alu;
    // ALU step 5
    e_regA_alu = and_gate(steps[4], ir[0]);
    s_acc_alu = e_regA_alu;
    // ALU step 6
    e_acc_alu = and_gate_3(steps[5], ir[0], not_gate(and_gate_3(ir[1], ir[2], ir[3])));
    s_regB_alu = e_acc_alu;
    (*ALU_ops)[0] = and_gate_3(ir[1], ir[0], steps[4]);
    (*ALU_ops)[1] = and_gate_3(ir[2], ir[0], steps[4]);
    (*ALU_ops)[2] = and_gate_3(ir[3], ir[0], steps[4]);

    // -------------------------- CONTROL SECTION ---------------------------

    wire_id_t e_regA = e_regA_alu;
    wire_id_t e_regB = e_regB_alu;
    wire_id_t s_regB = s_regB_alu;

    wire_id_t* dec_e_regA = decoder_2x4(&ir[4]);
    wire_id_t* dec_e_regB = decoder_2x4(&ir[6]);

    wire_id_t* dec_s_regB = decoder_2x4(&ir[6]);

    *e_R0 = or_gate(and_gate_3(clock_enable, e_regA, dec_e_regA[0]), and_gate_3(clock_enable, e_regB, dec_e_regB[0]));
    *e_R1 = or_gate(and_gate_3(clock_enable, e_regA, dec_e_regA[1]), and_gate_3(clock_enable, e_regB, dec_e_regB[1]));
    *e_R2 = or_gate(and_gate_3(clock_enable, e_regA, dec_e_regA[2]), and_gate_3(clock_enable, e_regB, dec_e_regB[2]));
    *e_R3 = or_gate(and_gate_3(clock_enable, e_regA, dec_e_regA[3]), and_gate_3(clock_enable, e_regB, dec_e_regB[3]));

    *s_R0 = and_gate_3(clock_set, s_regB, dec_s_regB[0]);
    *s_R1 = and_gate_3(clock_set, s_regB, dec_s_regB[1]);
    *s_R2 = and_gate_3(clock_set, s_regB, dec_s_regB[2]);
    *s_R3 = and_gate_3(clock_set, s_regB, dec_s_regB[3]);

    *s_TMP = and_gate(clock_set, s_tmp_alu);
    *s_ACC = and_gate(clock_set, s_acc_alu);
    *e_ACC = and_gate(clock_enable, e_acc_alu);
}

#endif // CONTROLER_H