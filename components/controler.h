#ifndef CONTROLER_H
#define CONTROLER_H

#include "circuit.h"
#include "gates.h"
#include "memory.h"

wire_id_t stepper_unit(wire_id_t not_clock, wire_id_t clock, wire_id_t in) {
    return bit_memory(bit_memory(in, clock), not_clock);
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

#endif // CONTROLER_H