
#include <stdbool.h>
#define ARENA_IMPLEMENTATION
#include "arena.h"
#include <stdio.h>
#include <stdlib.h>

static arena_t arena_ctx = {0};
#define CIRCUIT_ARENA_CONTEXT arena_ctx

#define CIRCUIT_IMPLEMENTATION
#define CIRCUIT_DEBUG_MODE false

#include "circuit.h"

gate_id_t inverter(wire_id_t in) {
    return new_nand_gate(in, in);
}

gate_id_t and_gate(wire_id_t inA, wire_id_t inB) {
    return inverter(new_wire(new_nand_gate(inA, inB)));
}

gate_id_t bit_memory(wire_id_t in, wire_id_t set) {
    gate_id_t gate1 = new_nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate2 = new_nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate3 = new_nand_gate(NO_INPUT, NO_INPUT);
    gate_id_t gate4 = new_nand_gate(NO_INPUT, NO_INPUT);
    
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
    gate_id_t* output = (gate_id_t*)arena_calloc(&arena_ctx, BUS_WIDTH, sizeof(gate_id_t));

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = bit_memory(inputs[i], set);
    }
    return output;
}

gate_id_t* enabler(wire_id_t inputs[BUS_WIDTH], wire_id_t enable) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&arena_ctx, BUS_WIDTH, sizeof(gate_id_t));

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = and_gate(inputs[i], enable);
    }
    return output;
}

void print_bus(bus_id_t bus) {
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        size_t nb_high = 0;
        for(size_t k = 0; k < buses.items[bus].wires[i].wires_in.count; k++) {
            nb_high += wires.items[buses.items[bus].wires[i].wires_in.items[k]].value;
        }
        assert((nb_high <= 1) && "bus is flickering");
        bool new_val;
        if(nb_high > 0) {
            new_val = true;
        } else {
            new_val = false;
        }
        printf("%d ", new_val);
    }
    printf("\n");
}

gate_id_t* registre(wire_id_t inputs[BUS_WIDTH], wire_id_t set, wire_id_t enable) {
    return enabler(new_wires(memory(inputs, set)), enable);
}

int main(void) {
    pin_t inputs[BUS_WIDTH] = {0};
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputs[i] = new_pin();
    }
    pin_t set = new_pin();
    pin_t enable = new_pin();

    bus_id_t bus = new_bus();

    add_bus_inputs(bus, inputs);
    add_bus_inputs(bus, new_wires(registre(wires_from_bus(bus), set, enable)));

    set_pin(inputs[0], false);
    set_pin(inputs[1], false);
    set_pin(inputs[2], true);
    set_pin(inputs[3], false);
    set_pin(inputs[4], false);
    set_pin(inputs[5], true);
    set_pin(inputs[6], false);
    set_pin(inputs[7], true);
    print_bus(bus);
    set_pin(set, true);
    set_pin(set, false);
    set_pin(inputs[0], false);
    set_pin(inputs[1], false);
    set_pin(inputs[2], false);
    set_pin(inputs[3], false);
    set_pin(inputs[4], false);
    set_pin(inputs[5], false);
    set_pin(inputs[6], false);
    set_pin(inputs[7], false);
    print_bus(bus);
    set_pin(enable, true);
    print_bus(bus);

    arena_free(&arena_ctx);
    return 0;
}