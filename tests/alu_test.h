#include "circuit.h"
#include "alu.h"
#include "cutest.h"
#include <stdlib.h>

TEST(r_shifter) {
    pin_t input[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input[i] = new_pin();
    }

    gate_id_t shift_out_ptr;

    set_pins(input, BUS_WIDTH, 255);
    pin_t* output = new_wires(r_shifter(input, NO_INPUT, &shift_out_ptr), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH-1; i++) {
        cute_assert(get_pin(output[i]) == true);
    }
    cute_assert(get_pin(output[BUS_WIDTH-1]) == false);
    cute_assert(get_pin(new_wire(shift_out_ptr)) == true);
}

TEST(l_shifter) {
    pin_t input[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input[i] = new_pin();
    }

    gate_id_t shift_out_ptr;

    set_pins(input, BUS_WIDTH, 255);
    pin_t* output = new_wires(l_shifter(input, NO_INPUT, &shift_out_ptr), BUS_WIDTH);

    cute_assert(get_pin(new_wire(shift_out_ptr)) == true);
    cute_assert(get_pin(output[0]) == false);
    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    } 
}

TEST(inverter) {
    pin_t input[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        input[i] = new_pin();
    }

    set_pins(input, BUS_WIDTH, 255);
    pin_t* output = new_wires(inverter(input), BUS_WIDTH);

    
    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == false);
    }
}