#ifndef MISC_H
#define MISC_H

#include "circuit.h"
#include "gates.h"
#include <stdlib.h>

wire_id_t* enabler(wire_id_t inputs[BUS_WIDTH], wire_id_t enable) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(wire_id_t));

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = and_gate(inputs[i], enable);
    }
    return output;
}

wire_id_t* decoder_2x4(wire_id_t inputs[2]) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 4, sizeof(wire_id_t));
    wire_id_t inverted_inputs[2] = {
        not_gate(inputs[0]),
        not_gate(inputs[1])
    };
    output[0] = and_gate(inverted_inputs[1], inverted_inputs[0]);
    output[1] = and_gate(inverted_inputs[1], inputs[0]);
    output[2] = and_gate(inputs[1], inverted_inputs[0]);
    output[3] = and_gate(inputs[1], inputs[0]);
    return output;
}

wire_id_t* decoder_3x8(wire_id_t inputs[3]) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 8, sizeof(wire_id_t));
    wire_id_t inverted_inputs[3] = {
        not_gate(inputs[0]),
        not_gate(inputs[1]),
        not_gate(inputs[2])
    };
    output[0] = and_gate_3(inverted_inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[1] = and_gate_3(inverted_inputs[2], inverted_inputs[1], inputs[0]);
    output[2] = and_gate_3(inverted_inputs[2], inputs[1], inverted_inputs[0]);
    output[3] = and_gate_3(inverted_inputs[2], inputs[1], inputs[0]);
    output[4] = and_gate_3(inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[5] = and_gate_3(inputs[2], inverted_inputs[1], inputs[0]);
    output[6] = and_gate_3(inputs[2], inputs[1], inverted_inputs[0]);
    output[7] = and_gate_3(inputs[2], inputs[1], inputs[0]);
    return output;
}

wire_id_t* decoder_4x16(wire_id_t inputs[4]) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 16, sizeof(wire_id_t));
    wire_id_t inverted_inputs[4] = {
        not_gate(inputs[0]),
        not_gate(inputs[1]),
        not_gate(inputs[2]),
        not_gate(inputs[3])
    };
    output[0] = and_gate_4(inverted_inputs[3], inverted_inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[1] = and_gate_4(inverted_inputs[3], inverted_inputs[2], inverted_inputs[1], inputs[0]);
    output[2] = and_gate_4(inverted_inputs[3], inverted_inputs[2], inputs[1], inverted_inputs[0]);
    output[3] = and_gate_4(inverted_inputs[3], inverted_inputs[2], inputs[1], inputs[0]);
    output[4] = and_gate_4(inverted_inputs[3], inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[5] = and_gate_4(inverted_inputs[3], inputs[2], inverted_inputs[1], inputs[0]);
    output[6] = and_gate_4(inverted_inputs[3], inputs[2], inputs[1], inverted_inputs[0]);
    output[7] = and_gate_4(inverted_inputs[3], inputs[2], inputs[1], inputs[0]);
    output[8] = and_gate_4(inputs[3], inverted_inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[9] = and_gate_4(inputs[3], inverted_inputs[2], inverted_inputs[1], inputs[0]);
    output[10] = and_gate_4(inputs[3], inverted_inputs[2], inputs[1], inverted_inputs[0]);
    output[11] = and_gate_4(inputs[3], inverted_inputs[2], inputs[1], inputs[0]);
    output[12] = and_gate_4(inputs[3], inputs[2], inverted_inputs[1], inverted_inputs[0]);
    output[13] = and_gate_4(inputs[3], inputs[2], inverted_inputs[1], inputs[0]);
    output[14] = and_gate_4(inputs[3], inputs[2], inputs[1], inverted_inputs[0]);
    output[15] = and_gate_4(inputs[3], inputs[2], inputs[1], inputs[0]);
    return output;
}

wire_id_t* bus1(wire_id_t inputs[BUS_WIDTH], wire_id_t b1) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 16, sizeof(wire_id_t));
    wire_id_t not_b1 = not_gate(b1);
    output[0] = or_gate(inputs[0], b1);
    output[1] = and_gate(inputs[1], not_b1);
    output[2] = and_gate(inputs[2], not_b1);
    output[3] = and_gate(inputs[3], not_b1);
    output[4] = and_gate(inputs[4], not_b1);
    output[5] = and_gate(inputs[5], not_b1);
    output[6] = and_gate(inputs[6], not_b1);
    output[7] = and_gate(inputs[7], not_b1);
    return output;
}

wire_id_t clockbit(wire_id_t start, wire_id_t* clk_e, wire_id_t* clk_s) {
    pin_t in = new_pin();
    wire_id_t clk;
    wire_id_t clk_delayed;
    wire_id_t c = not_gate(and_gate(start, in));
    clk = c;
    for(size_t i = 0; i < 10000; i++) {
        c = not_gate(c);
    }
    clk_delayed = c;
    for(size_t i = 0; i < 10000; i++) {
        c = not_gate(c);
    }
    connect_wires(c, in);
    *clk_e = or_gate(clk, clk_delayed);
    *clk_s = and_gate(clk, clk_delayed);
    return c;
}
#endif // MISC_H