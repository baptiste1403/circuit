#ifndef ALU_H
#define ALU_H

#include "gates.h"
#include "misc.h"
#include "memory.h"

gate_id_t* r_shifter(wire_id_t inputs[BUS_WIDTH], wire_id_t shift_in, gate_id_t* shift_out_ptr) {
    pin_t s = new_pin();
    set_pin(s, true);
    gate_id_t* reg_in = memory(inputs, s);
    
    gate_id_t inputs_out_reg[BUS_WIDTH] = {
        new_wire(reg_in[1]),
        new_wire(reg_in[2]),
        new_wire(reg_in[3]),
        new_wire(reg_in[4]),
        new_wire(reg_in[5]),
        new_wire(reg_in[6]),
        new_wire(reg_in[7]),
        shift_in,
    };
    if(shift_out_ptr != NULL) *shift_out_ptr = reg_in[0];
    return memory(inputs_out_reg, s);
}

gate_id_t* l_shifter(wire_id_t inputs[BUS_WIDTH], wire_id_t shift_in, gate_id_t* shift_out_ptr) {
    pin_t s = new_pin();
    set_pin(s, true);
    gate_id_t* reg_in = memory(inputs, s);
    
    gate_id_t inputs_out_reg[BUS_WIDTH] = {
        shift_in,
        new_wire(reg_in[0]),
        new_wire(reg_in[1]),
        new_wire(reg_in[2]),
        new_wire(reg_in[3]),
        new_wire(reg_in[4]),
        new_wire(reg_in[5]),
        new_wire(reg_in[6]),
        
    };
    if(shift_out_ptr != NULL) *shift_out_ptr = reg_in[7];
    return memory(inputs_out_reg, s);
}

gate_id_t* inverter(wire_id_t inputs[BUS_WIDTH]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    output[0] = not_gate(inputs[0]);
    output[1] = not_gate(inputs[1]);
    output[2] = not_gate(inputs[2]);
    output[3] = not_gate(inputs[3]);
    output[4] = not_gate(inputs[4]);
    output[5] = not_gate(inputs[5]);
    output[6] = not_gate(inputs[6]);
    output[7] = not_gate(inputs[7]);
    return output;
}

gate_id_t* ANDer(wire_id_t inputsA[BUS_WIDTH], wire_id_t inputsB[BUS_WIDTH]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    output[0] = and_gate(inputsA[0], inputsB[0]);
    output[1] = and_gate(inputsA[1], inputsB[1]);
    output[2] = and_gate(inputsA[2], inputsB[2]);
    output[3] = and_gate(inputsA[3], inputsB[3]);
    output[4] = and_gate(inputsA[4], inputsB[4]);
    output[5] = and_gate(inputsA[5], inputsB[5]);
    output[6] = and_gate(inputsA[6], inputsB[6]);
    output[7] = and_gate(inputsA[7], inputsB[7]);
    return output;
}

gate_id_t* ORer(wire_id_t inputsA[BUS_WIDTH], wire_id_t inputsB[BUS_WIDTH]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    output[0] = or_gate(inputsA[0], inputsB[0]);
    output[1] = or_gate(inputsA[1], inputsB[1]);
    output[2] = or_gate(inputsA[2], inputsB[2]);
    output[3] = or_gate(inputsA[3], inputsB[3]);
    output[4] = or_gate(inputsA[4], inputsB[4]);
    output[5] = or_gate(inputsA[5], inputsB[5]);
    output[6] = or_gate(inputsA[6], inputsB[6]);
    output[7] = or_gate(inputsA[7], inputsB[7]);
    return output;
}

gate_id_t* XORer(wire_id_t inputsA[BUS_WIDTH], wire_id_t inputsB[BUS_WIDTH]) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    output[0] = xor_gate(inputsA[0], inputsB[0]);
    output[1] = xor_gate(inputsA[1], inputsB[1]);
    output[2] = xor_gate(inputsA[2], inputsB[2]);
    output[3] = xor_gate(inputsA[3], inputsB[3]);
    output[4] = xor_gate(inputsA[4], inputsB[4]);
    output[5] = xor_gate(inputsA[5], inputsB[5]);
    output[6] = xor_gate(inputsA[6], inputsB[6]);
    output[7] = xor_gate(inputsA[7], inputsB[7]);
    return output;
}

gate_id_t XORer_comparator_bit(wire_id_t inA, wire_id_t inB, wire_id_t equal, wire_id_t larger, gate_id_t* equal_ptr, gate_id_t* larger_ptr) {
    gate_id_t xor_out = xor_gate(inA, inB);
    *equal_ptr = and_gate(new_wire(not_gate(new_wire(xor_out))), equal);
    *larger_ptr = or_gate(new_wire(and_gate_3(new_wire(xor_out), inA, equal)), larger);
    return xor_out;
}

gate_id_t* XORer_comparator(wire_id_t inputsA[BUS_WIDTH], wire_id_t inputsB[BUS_WIDTH], gate_id_t* equal_ptr, gate_id_t* larger_ptr) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    pin_t one = new_pin();
    set_pin(one, true);
    pin_t zero = new_pin();
    set_pin(zero, false);

    gate_id_t equal;
    gate_id_t larger;

    output[7] = XORer_comparator_bit(inputsA[7], inputsB[7], one, zero, &equal, &larger);
    output[6] = XORer_comparator_bit(inputsA[6], inputsB[6], new_wire(equal), new_wire(larger), &equal, &larger);
    output[5] = XORer_comparator_bit(inputsA[5], inputsB[5], new_wire(equal), new_wire(larger), &equal, &larger);
    output[4] = XORer_comparator_bit(inputsA[4], inputsB[4], new_wire(equal), new_wire(larger), &equal, &larger);
    output[3] = XORer_comparator_bit(inputsA[3], inputsB[3], new_wire(equal), new_wire(larger), &equal, &larger);
    output[2] = XORer_comparator_bit(inputsA[2], inputsB[2], new_wire(equal), new_wire(larger), &equal, &larger);
    output[1] = XORer_comparator_bit(inputsA[1], inputsB[1], new_wire(equal), new_wire(larger), &equal, &larger);
    output[0] = XORer_comparator_bit(inputsA[0], inputsB[0], new_wire(equal), new_wire(larger), &equal, &larger);
    *equal_ptr = equal;
    *larger_ptr = larger;
    return output;
}

gate_id_t full_add(wire_id_t inputA, wire_id_t inputB, wire_id_t carry_in, gate_id_t* carry_out_ptr) {
    gate_id_t xor1 = xor_gate(inputA, inputB);
    gate_id_t xor2 = xor_gate(new_wire(xor1), carry_in);
    *carry_out_ptr = or_gate(new_wire(and_gate(new_wire(xor1), carry_in)), new_wire(and_gate(inputA, inputB)));
    return xor2;
}

gate_id_t* adder(wire_id_t inputsA[BUS_WIDTH], wire_id_t inputsB[BUS_WIDTH], wire_id_t carry_in, gate_id_t* carry_out_ptr) {
    gate_id_t* output = (gate_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(gate_id_t));
    gate_id_t carry_out;
    output[0] = full_add(inputsA[0], inputsB[0], carry_in, &carry_out);
    output[1] = full_add(inputsA[1], inputsB[1], new_wire(carry_out), &carry_out);
    output[2] = full_add(inputsA[2], inputsB[2], new_wire(carry_out), &carry_out);
    output[3] = full_add(inputsA[3], inputsB[3], new_wire(carry_out), &carry_out);
    output[4] = full_add(inputsA[4], inputsB[4], new_wire(carry_out), &carry_out);
    output[5] = full_add(inputsA[5], inputsB[5], new_wire(carry_out), &carry_out);
    output[6] = full_add(inputsA[6], inputsB[6], new_wire(carry_out), &carry_out);
    output[7] = full_add(inputsA[7], inputsB[7], new_wire(carry_out), &carry_out);
    *carry_out_ptr = carry_out;
    return output;
}

gate_id_t zero(wire_id_t inputs[BUS_WIDTH]) {
    return not_gate(new_wire(or_gate_8(inputs)));
}

bus_id_t alu(bus_id_t busA, bus_id_t busB, wire_id_t carry_in, wire_id_t op[3], gate_id_t* larger_ptr, gate_id_t* equal_ptr, gate_id_t* zero_ptr, gate_id_t* carry_out_ptr) {
    wire_id_t* xorer = new_wires(XORer_comparator(wires_from_bus(busA), wires_from_bus(busB), equal_ptr, larger_ptr), BUS_WIDTH);
    wire_id_t* orer = new_wires(ORer(wires_from_bus(busA), wires_from_bus(busB)), BUS_WIDTH);
    wire_id_t* ander = new_wires(ANDer(wires_from_bus(busA), wires_from_bus(busB)), BUS_WIDTH);
    wire_id_t* invert = new_wires(inverter(wires_from_bus(busA)), BUS_WIDTH);

    gate_id_t carry_out_shl;
    gate_id_t carry_out_shr;
    gate_id_t carry_out_adder;

    wire_id_t* shl = new_wires(l_shifter(wires_from_bus(busA), carry_in, &carry_out_shl), BUS_WIDTH);
    wire_id_t* shr = new_wires(r_shifter(wires_from_bus(busA), carry_in, &carry_out_shr), BUS_WIDTH);
    wire_id_t* add = new_wires(adder(wires_from_bus(busA), wires_from_bus(busB), carry_in, &carry_out_adder), BUS_WIDTH);

    bus_id_t bus_out = new_bus();

    *zero_ptr = zero(wires_from_bus(bus_out));

    wire_id_t* decoder = new_wires(decoder_3x8(op), BUS_WIDTH);

    wire_id_t* e_add = new_wires(enabler(add, decoder[0]), BUS_WIDTH);
    wire_id_t* e_shr = new_wires(enabler(shr, decoder[1]), BUS_WIDTH);
    wire_id_t* e_shl = new_wires(enabler(shl, decoder[2]), BUS_WIDTH);
    wire_id_t* e_invert = new_wires(enabler(invert, decoder[3]), BUS_WIDTH);
    wire_id_t* e_ander = new_wires(enabler(ander, decoder[4]), BUS_WIDTH);
    wire_id_t* e_orer = new_wires(enabler(orer, decoder[5]), BUS_WIDTH);
    wire_id_t* e_xorer = new_wires(enabler(xorer, decoder[6]), BUS_WIDTH);

    for(size_t i = 0; i < BUS_WIDTH; i++) {
        wire_id_t or_gate_in[BUS_WIDTH] = {
            e_add[i],
            e_shr[i],
            e_shl[i],
            e_invert[i],
            e_ander[i],
            e_orer[i],
            e_xorer[i],
            NO_INPUT
        };
        add_bus_input(bus_out, i, new_wire(or_gate_8(or_gate_in)));
    }

    *carry_out_ptr = or_gate_3(new_wire(and_gate(new_wire(carry_out_adder), decoder[0])),
                              new_wire(and_gate(new_wire(carry_out_shr), decoder[1])),
                              new_wire(and_gate(new_wire(carry_out_shl), decoder[2])));
    
    return bus_out;
}

#endif // ALU_H