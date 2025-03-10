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

    wire_id_t* outputs = enabler(inputs, enable);
    set_pin(enable, false);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(outputs[i]) == false);
    }
    set_pin(enable, true);
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(outputs[i]) == true);
    }
}

TEST(decoder_2x4) {
    wire_id_t inputs[2];
    for(size_t i = 0; i < 2; i++) {
        inputs[i] = new_pin();
    }

    wire_id_t* outputs = decoder_2x4(inputs);
    for(size_t i = 0; i < 2; i++) {
        set_pins(inputs, 2, i);
        for(size_t j = 0; j < 4; j++) {
            cute_assert(get_pin(outputs[j]) == ((j == i) ? true : false));
        }
    }
}

TEST(decoder_3x8) {
    wire_id_t inputs[3];
    for(size_t i = 0; i < 3; i++) {
        inputs[i] = new_pin();
    }

    wire_id_t* outputs = decoder_3x8(inputs);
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

    wire_id_t* outputs = decoder_4x16(inputs);
    for(size_t i = 0; i < 16; i++) {
        set_pins(inputs, 4, i);
        for(size_t j = 0; j < 16; j++) {
            cute_assert(get_pin(outputs[j]) == ((j == i) ? true : false));
        }
    }
}

TEST(bus1) {
    pin_t inputs[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputs[i] = new_pin();
    }

    pin_t b1 = new_pin();

    wire_id_t* output = bus1(inputs, b1);

    set_pins(inputs, BUS_WIDTH, 152);

    cute_assert(get_pins(output, BUS_WIDTH) == 152);

    set_pin(b1, true);

    cute_assert(get_pins(output, BUS_WIDTH) == 1);
}