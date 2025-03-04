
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

gate_id_t* registre(wire_id_t inputs[BUS_WIDTH], wire_id_t set, wire_id_t enable) {
    return enabler(new_wires(memory(inputs, set), BUS_WIDTH), enable);
}

gate_id_t* decoder_4x16(wire_id_t inputs[4]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&arena_ctx, 16, sizeof(gate_id_t));
    wire_id_t inverted_inputs[4] = {
        new_wire(inverter(inputs[0])),
        new_wire(inverter(inputs[1])),
        new_wire(inverter(inputs[2])),
        new_wire(inverter(inputs[3]))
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

int main(void) {
    pin_t inputs[BUS_WIDTH] = {0};
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputs[i] = new_pin();
    }
    pin_t set = new_pin();
    pin_t enable = new_pin();

    bus_id_t bus = new_bus();

    add_bus_inputs(bus, inputs);
    add_bus_inputs(bus, new_wires(registre(wires_from_bus(bus), set, enable), BUS_WIDTH));

    set_pins(inputs, 234);
    print_bus(bus);
    set_pin(set, true);
    set_pin(set, false);
    set_pins(inputs, 0);
    print_bus(bus);
    set_pin(enable, true);
    print_bus(bus);

    print_ship_stat();

    pin_t pins[4] = {
        new_pin(),
        new_pin(),
        new_pin(),
        new_pin()
    };

    wire_id_t* decoded = new_wires(decoder_4x16(pins), 16);

    print_ship_stat();

    set_pin(pins[0], true);
    set_pin(pins[1], true);
    set_pin(pins[2], false);
    set_pin(pins[3], true);

    print_pins(pins, 4);
    print_pins(decoded, 16);

    print_ship_stat();

    pin_t inputs_io[BUS_WIDTH] = {0};
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputs_io[i] = new_pin();
    }
    pin_t s = new_pin();
    pin_t sa = new_pin();
    pin_t e = new_pin();
    bus_id_t io_bus = new_bus();
    add_bus_inputs(io_bus, inputs_io);
    ram(io_bus, sa, s, e);

    print_ship_stat();

    set_pins(inputs_io, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, 254);
    set_pin(s, true);
    set_pin(s, false);
    set_pins(inputs_io, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, 0);
    set_pin(e, true);

    print_bus(io_bus);


    arena_free(&arena_ctx);
    return 0;
}