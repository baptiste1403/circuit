#ifndef GATES_H
#define GATES_H

#include "circuit.h"

wire_id_t not_gate(wire_id_t in) {
    return nand_gate(in, in);
}

wire_id_t and_gate(wire_id_t inA, wire_id_t inB) {
    return not_gate(nand_gate(inA, inB));
}

wire_id_t and_gate_3(wire_id_t inA, wire_id_t inB, wire_id_t inC) {
    wire_id_t gate1 = and_gate(inA, inB);
    return and_gate(gate1, inC);
}

wire_id_t and_gate_4(wire_id_t inA, wire_id_t inB, wire_id_t inC, wire_id_t inD) {
    wire_id_t gate1 = and_gate(inA, inB);
    wire_id_t gate2 = and_gate(gate1, inC);
    return and_gate(gate2, inD);
}

wire_id_t or_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(not_gate(inA), not_gate(inB));
}

wire_id_t or_gate_3(wire_id_t inA, wire_id_t inB, wire_id_t inC) {
    wire_id_t gate1 = or_gate(inA, inB);
    return or_gate(gate1, inC);
}

wire_id_t or_gate_8(wire_id_t input[8]) {
    wire_id_t gate1 = or_gate(input[0], input[1]);
    wire_id_t gate2 = or_gate(gate1, input[2]);
    wire_id_t gate3 = or_gate(gate2, input[3]);
    wire_id_t gate4 = or_gate(gate3, input[4]);
    wire_id_t gate5 = or_gate(gate4, input[5]);
    wire_id_t gate6 = or_gate(gate5, input[6]);
    return or_gate(gate6, input[7]);
    
}

wire_id_t xor_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(nand_gate(not_gate(inA), inB), nand_gate(not_gate(inB), inA));
}

#endif // GATES_H