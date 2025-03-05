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

gate_id_t xor_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(new_wire(nand_gate(new_wire(not_gate(inA)), inB)), new_wire(nand_gate(new_wire(not_gate(inB)), inA)));
}

#endif // GATES_H