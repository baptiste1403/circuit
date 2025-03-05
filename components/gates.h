#ifndef GATES_H
#define GATES_H

#include "circuit.h"

gate_id_t not_gate(wire_id_t in) {
    return nand_gate(in, in);
}

gate_id_t and_gate(wire_id_t inA, wire_id_t inB) {
    return not_gate(new_wire(nand_gate(inA, inB)));
}

gate_id_t and_gate_3(wire_id_t inA, wire_id_t inB, wire_id_t inC) {
    gate_id_t gate1 = and_gate(inA, inB);
    return and_gate(new_wire(gate1), inC);
}

gate_id_t and_gate_4(wire_id_t inA, wire_id_t inB, wire_id_t inC, wire_id_t inD) {
    gate_id_t gate1 = and_gate(inA, inB);
    gate_id_t gate2 = and_gate(new_wire(gate1), inC);
    return and_gate(new_wire(gate2), inD);
}

gate_id_t or_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(new_wire(not_gate(inA)), new_wire(not_gate(inB)));
}

gate_id_t or_gate_3(wire_id_t inA, wire_id_t inB, wire_id_t inC) {
    gate_id_t gate1 = or_gate(inA, inB);
    return or_gate(new_wire(gate1), inC);
}

gate_id_t or_gate_8(wire_id_t input[8]) {
    gate_id_t gate1 = or_gate(input[0], input[1]);
    gate_id_t gate2 = or_gate(new_wire(gate1), input[2]);
    gate_id_t gate3 = or_gate(new_wire(gate2), input[3]);
    gate_id_t gate4 = or_gate(new_wire(gate3), input[4]);
    gate_id_t gate5 = or_gate(new_wire(gate4), input[5]);
    gate_id_t gate6 = or_gate(new_wire(gate5), input[6]);
    return or_gate(new_wire(gate6), input[7]);
    
}

gate_id_t xor_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(new_wire(nand_gate(new_wire(not_gate(inA)), inB)), new_wire(nand_gate(new_wire(not_gate(inB)), inA)));
}

#endif // GATES_H