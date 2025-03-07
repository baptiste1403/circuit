#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <time.h>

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

#ifndef CIRCUIT_ARENA_CONTEXT
    static arena_t circuit_arena_ctx = {0};
    #define CIRCUIT_ARENA_CONTEXT circuit_arena_ctx
#endif

#define BUS_WIDTH 8

typedef ssize_t gate_id_t;
typedef struct {
    ssize_t value;
} wire_id_t;

#define NO_WIRE ((wire_id_t){NO_INPUT})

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
    wire_id_t* items;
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

typedef struct {
    const char* name;
    wire_id_t id;
    bool value;
} watch_t;

typedef struct {
    watch_t* items;
    size_t count;
    size_t capacity;
} watches_t;

typedef wire_id_t pin_t;

wire_id_t nand_gate(wire_id_t inA, wire_id_t inB);
pin_t new_pin(void);
void set_pin(wire_id_t pin, bool value);
void set_pins(wire_id_t* wire_ids, size_t nb_pins, long unsigned value);
bool get_pin(wire_id_t pin);
unsigned long get_pins(wire_id_t* pins, size_t nb_pins);
void set_gate_input(wire_id_t gate, input_type_t input_num, wire_id_t wire);
void connect_wires(wire_id_t from, wire_id_t to);
void connect_gate(wire_id_t output, input_type_t input_num, wire_id_t input);
bus_id_t new_bus(void);
void add_bus_input(bus_id_t bus, size_t wire_num, wire_id_t wire);
void add_bus_inputs(bus_id_t bus, wire_id_t wires[BUS_WIDTH]);
wire_id_t wire_from_bus(bus_id_t bus, size_t wire_num);
wire_id_t* wires_from_bus(bus_id_t bus);
void add_watch(wire_id_t wire, const char* name);
unsigned long get_bus(bus_id_t bus);
void print_bus(bus_id_t bus);
void print_pins(pin_t* pins, size_t pin_size);
void print_ship_stat(void);

#endif // CIRCUIT_H