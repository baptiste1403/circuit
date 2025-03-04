#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#ifdef CIRCUIT_IMPLEMENTATION
    #define ARENA_IMPLEMENTATION
#endif
#include "arena.h"

#define NO_INPUT -1

#ifndef CIRCUIT_DEBUG_MODE
    #define CIRCUIT_DEBUG_MODE false
#endif

#if CIRCUIT_DEBUG_MODE==true
    #define debug(text, ...) printf((text), __VA_ARGS__)
#else
    #define debug(text, ...)
#endif

#define BUS_WIDTH 8

typedef ssize_t gate_id_t;
typedef ssize_t wire_id_t;
typedef ssize_t bus_id_t;

typedef struct {
    wire_id_t inputs[2];
    bool output;
} gate_t;

typedef enum {
    INPUT_A = 0,
    INPUT_B = 1
} input_type_t;

typedef struct {
    gate_t* items;
    ssize_t count;
    ssize_t capacity;
} gates_t;

typedef struct {
    gate_id_t input;
    bool value;
} wire_t;

typedef struct {
    ssize_t* items;
    size_t count;
    size_t capacity;
} ids_t;

typedef struct {
    ids_t wires_in;
    ids_t wires_out;
} bus_wire_t;

typedef struct {
    bus_wire_t wires[BUS_WIDTH];
} bus_t;

typedef struct {
    bus_t* items;
    size_t count;
    size_t capacity;
} buses_t;

typedef struct {
    wire_t* items;
    ssize_t count;
    ssize_t capacity;
} wires_t;

typedef wire_id_t pin_t;

wire_id_t new_wire(gate_id_t input);
wire_id_t* new_wires(gate_id_t* gates, size_t gates_size);
gate_id_t nand_gate(wire_id_t inA, wire_id_t inB);
pin_t new_pin();
void set_pin(wire_id_t pin, bool value);
void set_pins(wire_id_t wire_ids[BUS_WIDTH], unsigned char value);
void set_gate_input(gate_id_t gate, input_type_t input_num, wire_id_t wire);
void connect_gate(gate_id_t output, input_type_t input_num, gate_id_t input);
void set_wire_input(wire_id_t wire, gate_id_t gate);
void set_wires_inputs(wire_id_t wires[BUS_WIDTH], gate_id_t gates[BUS_WIDTH]);
bus_id_t new_bus();
void add_bus_input(bus_id_t bus, size_t wire_num, wire_id_t wire);
void add_bus_inputs(bus_id_t bus, wire_id_t wires[BUS_WIDTH]);
wire_id_t wire_from_bus(bus_id_t bus, size_t wire_num);
wire_id_t* wires_from_bus(bus_id_t bus);
void print_bus(bus_id_t bus);
void print_pins(pin_t* pins, size_t pin_size);
void print_ship_stat();

// #ifdef CIRCUIT_IMPLEMENTATION

#ifndef CIRCUIT_ARENA_CONTEXT
    static arena_t circuit_arena_ctx = {0};
    #define CIRCUIT_ARENA_CONTEXT circuit_arena_ctx
#endif

static gates_t gates = {0};
static wires_t wires = {0};
static buses_t buses = {0};

void simulate();

wire_id_t new_wire(gate_id_t input) {
    wire_t wire = {0};
    wire.input = input;
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &wires, wire);
    simulate();
    return wires.count-1;
}

wire_id_t* new_wires(gate_id_t* gates, size_t gates_size) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, gates_size, sizeof(wire_id_t));
    for(size_t i = 0; i < gates_size; i++) {
        output[i] = new_wire(gates[i]);
    }
    return output;
}

gate_id_t nand_gate(wire_id_t inA, wire_id_t inB) {
    gate_t gate = {0};
    gate.inputs[0] = inA;
    gate.inputs[1] = inB;
    gate.output = true;
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &gates, gate);
    simulate();
    return gates.count-1;
}

pin_t new_pin() {
    return new_wire(NO_INPUT);
}

void set_pin(wire_id_t pin, bool value) {
    wires.items[pin].value = value;
    debug("set pin(%ld) => %d\n", pin, value);
    simulate();
}

void set_pins(wire_id_t wire_ids[BUS_WIDTH], unsigned char value) {
    unsigned char mask = 1;
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        set_pin(wire_ids[i], (((mask << i) & value) > 0) ? true : false); 
    }
}

void set_gate_input(gate_id_t gate, input_type_t input_num, wire_id_t wire) {
    gates.items[gate].inputs[input_num] = wire;
    simulate();
}

void connect_gate(gate_id_t output, input_type_t input_num, gate_id_t input) {
    set_gate_input(input, input_num, new_wire(output));
}

void set_wire_input(wire_id_t wire, gate_id_t gate) {
    wires.items[wire].input = gate;
    simulate();
}

void set_wires_inputs(wire_id_t wire_ids[BUS_WIDTH], gate_id_t gate_ids[BUS_WIDTH]) {
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        set_wire_input(wire_ids[i], gate_ids[i]);
    }
}

bus_id_t new_bus() {
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &buses, (bus_t){0});
    return buses.count-1;
}

void add_bus_input(bus_id_t bus, size_t wire_num, wire_id_t wire) {
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &buses.items[bus].wires[wire_num].wires_in, wire);
    simulate();
}

void add_bus_inputs(bus_id_t bus, wire_id_t wire_ids[BUS_WIDTH]) {
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        add_bus_input(bus, i, wire_ids[i]);
    }
}

wire_id_t wire_from_bus(bus_id_t bus, size_t wire_num) {
    wire_id_t wire = new_wire(NO_INPUT);
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &buses.items[bus].wires[wire_num].wires_out, wire);
    simulate();
    return wire;
}

wire_id_t* wires_from_bus(bus_id_t bus) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, BUS_WIDTH, sizeof(wire_id_t));
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        output[i] = wire_from_bus(bus, i);
    }
    return output;
}

void update_buses() {
    for(size_t i = 0; i < buses.count; i++) {
        for(size_t j = 0; j < BUS_WIDTH; j++) {
            size_t nb_high = 0;
            for(size_t k = 0; k < buses.items[i].wires[j].wires_in.count; k++) {
                nb_high += wires.items[buses.items[i].wires[j].wires_in.items[k]].value;
            }
            debug("nb_high %lu \n", nb_high);
            assert((nb_high <= 1) && "bus is flickering");
            bool new_val;
            if(nb_high > 0) {
                new_val = true;
            } else {
                new_val = false;
            }
            for(size_t k = 0; k < buses.items[i].wires[j].wires_out.count; k++) {
                wires.items[buses.items[i].wires[j].wires_out.items[k]].value = new_val;
            }
        }
    }
}

void update_wires() {
    for(ssize_t i = 0; i < wires.count; i++) {
        if(wires.items[i].input == NO_INPUT) continue;
        wires.items[i].value = gates.items[wires.items[i].input].output;
    }
}

bool update_gates() {
    bool stable = true;
    for(ssize_t i = 0; i < gates.count; i++) {
        bool inA = (gates.items[i].inputs[0] != NO_INPUT) ? wires.items[gates.items[i].inputs[0]].value : false;
        bool inB = (gates.items[i].inputs[1] != NO_INPUT) ? wires.items[gates.items[i].inputs[1]].value : false;
        if(gates.items[i].output != !(inA && inB)) {
            gates.items[i].output = !(inA && inB);
            debug("%d, %d => %d\n", inA, inB, gates.items[i].output);
            stable = false;
        }
    }
    return stable;
}

void simulate() {
    do {
        update_wires();
        update_buses();
    } while(!update_gates());
}

void print_bus(bus_id_t bus) {
    for(ssize_t i = BUS_WIDTH-1; i >= 0; i--) {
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

void print_pins(pin_t* pins, size_t pin_size) {
    for(ssize_t i = pin_size-1; i >= 0; i--) {
        printf("%d ", wires.items[pins[i]].value);
    }
    printf("\n");
}

void print_ship_stat() {
    printf("\nchip info:\n");
    printf("   number of NAND gates : %lu\n", gates.count);
    printf("   number of wires : %lu\n", wires.count);
    printf("   number of buses : %lu\n\n", buses.count);
}

// #endif // CIRCUIT_IMPLEMENTATION
#endif // CIRCUIT_H