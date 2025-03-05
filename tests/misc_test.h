#include "circuit.h"
#include "misc.h"
#include "cutest.h"

TEST(enabler) {
    wire_id_t enable = new_pin();
    wire_id_t inputs[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputs[i] = new_pin();
        set_pin(inputs[i], true);
    }

    wire_id_t* outputs = new_wires(enabler(inputs, enable) ,BUS_WIDTH);
    set_pin(enable, false);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(outputs[i]) == false);
    }
    set_pin(enable, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(outputs[i]) == true);
    }
}

TEST(decoder_3x8) {
    wire_id_t inputs[3];
    for(size_t i = 0; i < 3; i++) {
        inputs[i] = new_pin();
    }

    wire_id_t* outputs = new_wires(decoder_3x8(inputs), 8);
    for(size_t i = 0; i < 8; i++) {
        set_pins(inputs, 3, i);
        for(size_t j = 0; j < 8; j++) {
            cute_assert(get_pin(outputs[j]) == ((j == i) ? true : false));
        }
    }
}

TEST(decoder_4x16) {
    wire_id_t inputs[4];
    for(size_t i = 0; i < 4; i++) {
        inputs[i] = new_pin();
    }

    wire_id_t* outputs = new_wires(decoder_4x16(inputs), 16);
    for(size_t i = 0; i < 16; i++) {
        set_pins(inputs, 4, i);
        for(size_t j = 0; j < 16; j++) {
            cute_assert(get_pin(outputs[j]) == ((j == i) ? true : false));
        }
    }
}