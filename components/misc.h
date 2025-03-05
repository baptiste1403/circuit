#ifndef MISC_H
#define MISC_H

#include "circuit.h"
#include "gates.h"

gate_id_t* enabler(wire_id_t inputs[BUS_WIDTH], wire_id_t enable) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = and_gate(inputs[i], enable);
    }
    return output;
}

gate_id_t* decoder_3x8(wire_id_t inputs[3]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 8, sizeof(gate_id_t));
    wire_id_t inverted_inputs[3] = {
        new_wire(not_gate(inputs[0])),
        new_wire(not_gate(inputs[1])),
        new_wire(not_gate(inputs[2]))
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

gate_id_t* decoder_4x16(wire_id_t inputs[4]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, 16, sizeof(gate_id_t));
    wire_id_t inverted_inputs[4] = {
        new_wire(not_gate(inputs[0])),
        new_wire(not_gate(inputs[1])),
        new_wire(not_gate(inputs[2])),
        new_wire(not_gate(inputs[3]))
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

#endif // MISC_H