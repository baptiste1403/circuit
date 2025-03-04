#ifndef GATES_H
#define GATES_H

#include "circuit.h"

gate_id_t inverter(wire_id_t in) {
    return nand_gate(in, in);
}

gate_id_t and_gate(wire_id_t inA, wire_id_t inB) {
    return inverter(new_wire(nand_gate(inA, inB)));
}

gate_id_t and_gate_4(wire_id_t inA, wire_id_t inB, wire_id_t inC, wire_id_t inD) {
    gate_id_t gate1 = and_gate(inA, inB);
    gate_id_t gate2 = and_gate(new_wire(gate1), inC);
    gate_id_t gate3 = and_gate(new_wire(gate2), inD);
    return gate3;
}

gate_id_t or_gate(wire_id_t inA, wire_id_t inB) {
    return and_gate(new_wire(inverter(inA)), new_wire(inverter(inB)));
}

gate_id_t xor_gate(wire_id_t inA, wire_id_t inB) {
    return nand_gate(new_wire(nand_gate(new_wire(inverter(inA)), inB)), new_wire(nand_gate(new_wire(inverter(inB)), inA)));
}

#endif // GATES_H