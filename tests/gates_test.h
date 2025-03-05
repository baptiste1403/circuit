#include "circuit.h"
#include "gates.h"
#include "cutest.h"

TEST(nand_gate) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t out = new_wire(nand_gate(pinA, pinB));

    set_pin(pinA, false);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, false);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == false);
}

TEST(not_gate) {
    pin_t pin = new_pin();
    pin_t out = new_wire(not_gate(pin));

    set_pin(pin, false);
    cute_assert(get_pin(out) == true);

    set_pin(pin, true);
    cute_assert(get_pin(out) == false);
}

TEST(and_gate) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t out = new_wire(and_gate(pinA, pinB));

    set_pin(pinA, false);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, false);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == true);
}

TEST(and_gate_3) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t pinC = new_pin();
    pin_t out = new_wire(and_gate_3(pinA, pinB, pinC));

    set_pin(pinA, false);
    set_pin(pinB, false);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, true);
    cute_assert(get_pin(out) == true);
}

TEST(and_gate_4) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t pinC = new_pin();
    pin_t pinD = new_pin();
    pin_t out = new_wire(and_gate_4(pinA, pinB, pinC, pinD));

    set_pin(pinA, false);
    set_pin(pinB, false);
    set_pin(pinC, false);
    set_pin(pinD, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    set_pin(pinC, false);
    set_pin(pinD, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, false);
    set_pin(pinD, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, true);
    set_pin(pinD, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, true);
    set_pin(pinD, true);
    cute_assert(get_pin(out) == true);

}

TEST(and_gate_8) {
    pin_t input[8];
    for(size_t i = 0; i < 8; i++) {
        input[i] = new_pin();
    }

    pin_t out = new_wire(or_gate_8(input));

    cute_assert(get_pin(out) == false);
    for(size_t i = 1; i < 255; i++) {
        set_pins(input, 8, i);
        cute_assert(get_pin(out) == true);
    }
}

TEST(or_gate) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t out = new_wire(or_gate(pinA, pinB));

    set_pin(pinA, false);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, false);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == true);
}

TEST(or_gate_3) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t pinC = new_pin();
    pin_t out = new_wire(or_gate_3(pinA, pinB, pinC));

    set_pin(pinA, false);
    set_pin(pinB, false);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, true);
    set_pin(pinC, true);
    cute_assert(get_pin(out) == true);
}

TEST(xor_gate) {
    pin_t pinA = new_pin();
    pin_t pinB = new_pin();
    pin_t out = new_wire(xor_gate(pinA, pinB));

    set_pin(pinA, false);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == false);

    set_pin(pinA, true);
    set_pin(pinB, false);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, false);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == true);

    set_pin(pinA, true);
    set_pin(pinB, true);
    cute_assert(get_pin(out) == false);
}