#include "circuit.h"
#include "memory.h"
#include "cutest.h"
#include <stdlib.h>

TEST(bit_memory) {
    pin_t in = new_pin();
    pin_t set = new_pin();

    pin_t out = new_wire(bit_memory(in, set));

    set_pin(in, false);
    set_pin(set, false);
    cute_assert(get_pin(out) == false);
    set_pin(set, true);
    cute_assert(get_pin(out) == false);
    set_pin(in, true);
    cute_assert(get_pin(out) == true);
    set_pin(set, false);
    set_pin(in, false);
    cute_assert(get_pin(out) == true);
    set_pin(set, true);
    cute_assert(get_pin(out) == false);
}

TEST(memory) {
    pin_t in[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        in[i] = new_pin();
    }
    pin_t set = new_pin();

    pin_t* out = new_wires(memory(in, set), BUS_WIDTH);

    set_pins(in, BUS_WIDTH, 255);
    set_pin(set, false);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pins(in, BUS_WIDTH, 255);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pin(set, false);
    set_pins(in, BUS_WIDTH, 0);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
}

TEST(registre) {
    pin_t in[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        in[i] = new_pin();
    }
    pin_t set = new_pin();
    pin_t enable = new_pin();

    pin_t* out = new_wires(registre(in, set, enable), BUS_WIDTH);

    set_pin(enable, true);
    set_pins(in, BUS_WIDTH, 255);
    set_pin(set, false);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pins(in, BUS_WIDTH, 255);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pin(set, false);
    set_pins(in, BUS_WIDTH, 0);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }

    set_pin(enable, false);
    set_pins(in, BUS_WIDTH, 255);
    set_pin(set, false);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pins(in, BUS_WIDTH, 255);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pin(set, false);
    set_pins(in, BUS_WIDTH, 0);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    set_pin(set, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
}

TEST(ram) {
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

    set_pins(inputs_io, BUS_WIDTH, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, BUS_WIDTH, 255);
    set_pin(s, true);
    set_pin(s, false);
    set_pins(inputs_io, BUS_WIDTH, 10);
    set_pin(sa, true);
    set_pin(sa, false);
    set_pins(inputs_io, BUS_WIDTH, 0);
    set_pin(e, true);

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(wire_from_bus(io_bus, i)) == true);
    }
}