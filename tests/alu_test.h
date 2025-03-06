#include "circuit.h"
#include "alu.h"
#include "cutest.h"
#include "misc.h"
#include <stdbool.h>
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

TEST(ANDer) {
    pin_t inputA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputA[i] = new_pin();
    }

    pin_t inputB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputB[i] = new_pin();
    }

    set_pins(inputA, BUS_WIDTH, 85);
    set_pins(inputB, BUS_WIDTH, 170);

    pin_t* output = new_wires(ANDer(inputA, inputB), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == false);
    }
}

TEST(ORer) {
    pin_t inputA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputA[i] = new_pin();
    }

    pin_t inputB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputB[i] = new_pin();
    }

    set_pins(inputA, BUS_WIDTH, 85);
    set_pins(inputB, BUS_WIDTH, 170);

    pin_t* output = new_wires(ORer(inputA, inputB), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    }
}

TEST(XORer) {
    pin_t inputA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputA[i] = new_pin();
    }

    pin_t inputB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputB[i] = new_pin();
    }

    set_pins(inputA, BUS_WIDTH, 85);
    set_pins(inputB, BUS_WIDTH, 170);

    pin_t* output = new_wires(XORer(inputA, inputB), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    }

    set_pins(inputA, BUS_WIDTH, 170);
    set_pins(inputB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == false);
    }
}

TEST(XORer_comparator) {
    pin_t inputA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputA[i] = new_pin();
    }

    pin_t inputB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputB[i] = new_pin();
    }

    gate_id_t equal;
    gate_id_t larger;

    set_pins(inputA, BUS_WIDTH, 85);
    set_pins(inputB, BUS_WIDTH, 170);

    pin_t* output = new_wires(XORer_comparator(inputA, inputB, &equal, &larger), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    }
    cute_assert(get_pin(new_wire(equal)) == false);
    cute_assert(get_pin(new_wire(larger)) == false);

    set_pins(inputA, BUS_WIDTH, 170);
    set_pins(inputB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == false);
    }
    cute_assert(get_pin(new_wire(equal)) == true);

    set_pins(inputA, BUS_WIDTH, 170);
    set_pins(inputB, BUS_WIDTH, 85);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    }
    cute_assert(get_pin(new_wire(equal)) == false);
    cute_assert(get_pin(new_wire(larger)) == true);
}

TEST(adder) {
    pin_t inputA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputA[i] = new_pin();
    }

    pin_t inputB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inputB[i] = new_pin();
    }

    pin_t carry_in = new_pin();

    gate_id_t carry_out;

    set_pins(inputA, BUS_WIDTH, 87);
    set_pins(inputB, BUS_WIDTH, 168);

    pin_t* output = new_wires(adder(inputA, inputB, carry_in, &carry_out), BUS_WIDTH);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == true);
    }
    cute_assert(get_pin(new_wire(carry_out)) == false);

    set_pins(inputA, BUS_WIDTH, 87);
    set_pins(inputB, BUS_WIDTH, 169);
    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(output[i]) == false);
    }
    cute_assert(get_pin(new_wire(carry_out)) == true);
}

TEST(zero) {
    pin_t input[8];
    for(size_t i = 0; i < 8; i++) {
        input[i] = new_pin();
    }

    pin_t out = new_wire(zero(input));

    cute_assert(get_pin(out) == true);
    for(size_t i = 1; i < 255; i++) {
        set_pins(input, 8, i);
        cute_assert(get_pin(out) == false);
    }
}

TEST(ALU) {

    bus_id_t busA = new_bus();
    bus_id_t busB = new_bus();

    pin_t inA[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inA[i] = new_pin();
    }
    pin_t inB[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        inB[i] = new_pin();
    }

    add_bus_inputs(busA, inA);
    add_bus_inputs(busB, inB);

    pin_t carry_in = new_pin();
    pin_t op[3] = {new_pin(), new_pin(), new_pin()};

    gate_id_t larger;
    gate_id_t equal;
    gate_id_t zero;
    gate_id_t carry_out;

    bus_id_t out_bus = alu(busA, busB, carry_in, op, &larger, &equal, &zero, &carry_out);

    pin_t* out = wires_from_bus(out_bus);

    // ADDER

    set_pins(op, 3, 0);
    set_pins(inA, BUS_WIDTH, 200);
    set_pins(inB, BUS_WIDTH, 55);

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    cute_assert(get_pin(new_wire(carry_out)) == false);

    set_pins(inA, BUS_WIDTH, 200);
    set_pins(inB, BUS_WIDTH, 56);

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    cute_assert(get_pin(new_wire(carry_out)) == true);

    set_pins(inA, BUS_WIDTH, 200);
    set_pins(inB, BUS_WIDTH, 55);
    set_pin(carry_in, true);

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }
    cute_assert(get_pin(new_wire(carry_out)) == true);

    // SHR

    set_pins(op, 3, 1);
    set_pins(inA, BUS_WIDTH, 255);
    set_pin(carry_in, false);

    for(size_t i = 0; i < BUS_WIDTH-1; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    cute_assert(get_pin(out[7]) == false);
    cute_assert(get_pin(new_wire(carry_out)) == true);

    set_pins(inA, BUS_WIDTH, 255);
    set_pin(carry_in, true);

    for(size_t i = 0; i < BUS_WIDTH-1; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    cute_assert(get_pin(out[7]) == true);
    cute_assert(get_pin(new_wire(carry_out)) == true);

    // SHL

    set_pins(op, 3, 2);
    set_pins(inA, BUS_WIDTH, 255);
    set_pin(carry_in, false);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    cute_assert(get_pin(out[0]) == false);
    cute_assert(get_pin(new_wire(carry_out)) == true);

    set_pins(inA, BUS_WIDTH, 255);
    set_pin(carry_in, true);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }
    cute_assert(get_pin(out[0]) == true);
    cute_assert(get_pin(new_wire(carry_out)) == true);

    // INVERTER

    set_pins(op, 3, 3);
    set_pins(inA, BUS_WIDTH, 255);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }

    set_pins(inA, BUS_WIDTH, 0);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }

    // ANDER
    set_pins(op, 3, 4);
    set_pins(inA, BUS_WIDTH, 85);
    set_pins(inB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }

    // ORER

    set_pins(op, 3, 5);
    set_pins(inA, BUS_WIDTH, 85);
    set_pins(inB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }

    // XORER

    set_pins(op, 3, 6);
    set_pins(inA, BUS_WIDTH, 85);
    set_pins(inB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == true);
    }

    set_pins(inA, BUS_WIDTH, 170);
    set_pins(inB, BUS_WIDTH, 170);

    for(size_t i = 1; i < BUS_WIDTH; i++) {
        cute_assert(get_pin(out[i]) == false);
    }

    // COMPARATOR

    set_pins(op, 3, 7);

    set_pins(inA, BUS_WIDTH, 85);
    set_pins(inB, BUS_WIDTH, 170);
    cute_assert(get_pin(new_wire(larger)) == false);
    cute_assert(get_pin(new_wire(equal)) == false);

    set_pins(inA, BUS_WIDTH, 170);
    set_pins(inB, BUS_WIDTH, 170);
    cute_assert(get_pin(new_wire(equal)) == true);

    set_pins(inA, BUS_WIDTH, 200);
    set_pins(inB, BUS_WIDTH, 170);
    cute_assert(get_pin(new_wire(larger)) == true);
    cute_assert(get_pin(new_wire(equal)) == false);

    set_pins(inA, BUS_WIDTH, 0);
    set_pins(inB, BUS_WIDTH, 0);

    cute_assert(get_pin(new_wire(equal)) == true);
    cute_assert(get_pin(new_wire(zero)) == true);
}