#include <stdbool.h>
#define ARENA_IMPLEMENTATION
#include "arena.h"
#include <stdio.h>
#include <stdlib.h>

static arena_t arena_ctx = {0};
#define CIRCUIT_ARENA_CONTEXT arena_ctx
#define CIRCUIT_DEBUG_MODE false

#include "circuit.h"
#include "gates.h"
#include "misc.h"
#include "memory.h"
#include "alu.h"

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

    set_pins(inputs, BUS_WIDTH, 234);
    print_bus(bus);
    set_pin(set, true);
    set_pin(set, false);
    set_pins(inputs, BUS_WIDTH, 0);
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

    set_pins(inputs_io, BUS_WIDTH, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, BUS_WIDTH, 254);
    set_pin(s, true);
    set_pin(s, false);
    set_pins(inputs_io, BUS_WIDTH, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, BUS_WIDTH, 0);
    set_pin(e, true);

    print_bus(io_bus);

    pin_t xorA = new_pin();
    pin_t xorB = new_pin();

    pin_t xor_out = new_wire(xor_gate(xorA, xorB));
    print_pins(&xor_out, 1);
    set_pin(xorA, true);
    set_pin(xorB, false);
    print_pins(&xor_out, 1);
    set_pin(xorA, false);
    set_pin(xorB, true);
    print_pins(&xor_out, 1);
    set_pin(xorA, true);
    set_pin(xorB, true);
    print_pins(&xor_out, 1);

    pin_t input_shift_r[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input_shift_r[i] = new_pin();
    }

    set_pins(input_shift_r, BUS_WIDTH, 63);
    pin_t* output_shift_r = new_wires(r_shifter(input_shift_r, NO_INPUT, NULL), BUS_WIDTH);
    print_pins(input_shift_r, BUS_WIDTH);
    print_pins(output_shift_r, BUS_WIDTH);

    pin_t input_shift_l[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input_shift_l[i] = new_pin();
    }

    set_pins(input_shift_l, BUS_WIDTH, 63);
    pin_t* output_shift_l = new_wires(l_shifter(input_shift_l, NO_INPUT, NULL), BUS_WIDTH);
    print_pins(input_shift_l, BUS_WIDTH);
    print_pins(output_shift_l, BUS_WIDTH);

    pin_t input_inverter[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input_inverter[i] = new_pin();
    }

    set_pins(input_inverter, BUS_WIDTH, 63);
    pin_t* output_inverter = new_wires(inverter(input_inverter), BUS_WIDTH);
    print_pins(input_inverter, BUS_WIDTH);
    print_pins(output_inverter, BUS_WIDTH);

    arena_free(&arena_ctx);
    return 0;
}