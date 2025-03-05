#ifndef MEMORY_H
#define MEMORY_H

#include "circuit.h"
#include "gates.h"
#include "misc.h"

gate_id_t bit_memory(wire_id_t in, wire_id_t set) {
    gate_id_t gate1 = nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate2 = nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate3 = nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate4 = nand_gate(NO_INPUT, NO_INPUT);
    
    set_gate_input(gate1, INPUT_A, in);
    set_gate_input(gate2, INPUT_B, set);
    set_gate_input(gate1, INPUT_B, set);
    connect_gate(gate1, INPUT_A, gate2);
    connect_gate(gate1, INPUT_A, gate3);
    connect_gate(gate2, INPUT_B, gate4);
    connect_gate(gate4, INPUT_B, gate3);
    connect_gate(gate3, INPUT_A, gate4);
    return gate3;
}

gate_id_t* memory(wire_id_t inputs[BUS_WIDTH], wire_id_t set) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = bit_memory(inputs[i], set);
    }
    return output;
}

gate_id_t* registre(wire_id_t inputs[BUS_WIDTH], wire_id_t set, wire_id_t enable) {
    return enabler(new_wires(memory(inputs, set), BUS_WIDTH), enable);
}

void ram_registre(wire_id_t x, wire_id_t y, wire_id_t set, wire_id_t enable, bus_id_t io_bus) {
    gate_id_t selector = and_gate(x, y);
    gate_id_t s = and_gate(new_wire(selector), set);
    gate_id_t e = and_gate(new_wire(selector), enable);
    add_bus_inputs(io_bus, new_wires(registre(wires_from_bus(io_bus), new_wire(s), new_wire(e)), BUS_WIDTH));
}

void ram(bus_id_t io_bus, wire_id_t sa, wire_id_t s, wire_id_t e) {
    gate_id_t* addresses = memory(wires_from_bus(io_bus), sa);
    wire_id_t in_decoder_x[4] = {
        new_wire(addresses[0]),
        new_wire(addresses[1]),
        new_wire(addresses[2]),
        new_wire(addresses[3])
    };
    wire_id_t in_decoder_y[4] = {
        new_wire(addresses[4]),
        new_wire(addresses[5]),
        new_wire(addresses[6]),
        new_wire(addresses[7])
    };

    gate_id_t* decoder_x = decoder_4x16(in_decoder_x);
    gate_id_t* decoder_y = decoder_4x16(in_decoder_y);

    for(size_t x = 0; x < 16; x++) {
        for(size_t y = 0; y < 16; y++) {
            ram_registre(new_wire(decoder_x[x]), new_wire(decoder_y[y]), s, e, io_bus);
        }
    }
}

#endif // MEMORY_H