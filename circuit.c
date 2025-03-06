#include "circuit.h"
#include "arena.h"

static gates_t gates = {0};
static wires_t wires = {0};
static buses_t buses = {0};

static watches_t watches = {0};

void simulate(void);

wire_id_t new_wire(gate_id_t input) {
    wire_t wire = {0};
    wire.input = input;
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &wires, wire);
    simulate();
    return (wire_id_t){wires.count-1};
}

wire_id_t* new_wires(gate_id_t* gates, size_t gates_size) {
    wire_id_t* output = (wire_id_t*)arena_calloc(&CIRCUIT_ARENA_CONTEXT, gates_size, sizeof(wire_id_t));
    for(size_t i = 0; i < gates_size; i++) {
        output[i] = new_wire(gates[i]);
    }
    return output;
}

wire_id_t nand_gate(wire_id_t inA, wire_id_t inB) {
    gate_t gate = {0};
    gate.inputs[0] = inA;
    gate.inputs[1] = inB;
    gate.output = true;
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &gates, gate);
    simulate();
    return new_wire(gates.count-1);
}

pin_t new_pin(void) {
    return new_wire(NO_INPUT);
}

void set_pin(wire_id_t pin, bool value) {
    wires.items[pin.value].value = value;
    debug("set pin(%ld) => %d\n", pin, value);
    simulate();
}

void set_pins(wire_id_t* wire_ids, size_t nb_pins, long unsigned value) {
    long unsigned mask = 1;
    for(size_t i = 0; i < nb_pins; i++) {
        set_pin(wire_ids[i], (((mask << i) & value) > 0) ? true : false);
    }
}

bool get_pin(wire_id_t pin) {
    return wires.items[pin.value].value;
}

unsigned long get_pins(wire_id_t* pins, size_t nb_pins) {
    unsigned long res = 0;
    for (size_t i = 0; i < nb_pins; i++) {
        if(get_pin(pins[i])) {
            res |= 1 << i;
        }
    }
    return res;
}

void set_gate_input(wire_id_t gate, input_type_t input_num, wire_id_t wire) {
    assert(gate.value != NO_INPUT);
    gate_id_t gate_id = wires.items[gate.value].input;
    gates.items[gate_id].inputs[input_num] = wire;
    simulate();
}

void connect_gate(wire_id_t output, input_type_t input_num, wire_id_t input) {
    set_gate_input(input, input_num, output);
}

void set_wire_input(wire_id_t wire, gate_id_t gate) {
    wires.items[wire.value].input = gate;
    simulate();
}

void set_wires_inputs(wire_id_t wire_ids[BUS_WIDTH], gate_id_t gate_ids[BUS_WIDTH]) {
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        set_wire_input(wire_ids[i], gate_ids[i]);
    }
}

bus_id_t new_bus(void) {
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

void add_watch(wire_id_t wire, const char* name) {
    watch_t watch = {
        .name = name,
        .id = wire,
        .value = false,
        .clock_init = false
    };
    arena_da_append(&CIRCUIT_ARENA_CONTEXT, &watches, watch);
}

void update_buses(void) {
    for(size_t i = 0; i < buses.count; i++) {
        for(size_t j = 0; j < BUS_WIDTH; j++) {
            size_t nb_high = 0;
            for(size_t k = 0; k < buses.items[i].wires[j].wires_in.count; k++) {
                nb_high += wires.items[buses.items[i].wires[j].wires_in.items[k].value].value;
            }
            assert((nb_high <= 1) && "bus is flickering");
            bool new_val;
            if(nb_high > 0) {
                new_val = true;
            } else {
                new_val = false;
            }
            for(size_t k = 0; k < buses.items[i].wires[j].wires_out.count; k++) {
                wires.items[buses.items[i].wires[j].wires_out.items[k].value].value = new_val;
            }
        }
    }
}

void update_wires(void) {
    for(ssize_t i = 0; i < wires.count; i++) {
        if(wires.items[i].input == NO_INPUT) continue;
        wires.items[i].value = gates.items[wires.items[i].input].output;
    }
}

bool update_gates(void) {
    bool stable = true;
    for(ssize_t i = 0; i < gates.count; i++) {
        bool inA = (gates.items[i].inputs[0].value != NO_INPUT) ? wires.items[gates.items[i].inputs[0].value].value : false;
        bool inB = (gates.items[i].inputs[1].value != NO_INPUT) ? wires.items[gates.items[i].inputs[1].value].value : false;
        if(gates.items[i].output != !(inA && inB)) {
            gates.items[i].output = !(inA && inB);
            debug("%d, %d => %d\n", inA, inB, gates.items[i].output);
            stable = false;
        }
    }
    return stable;
}

void trigger_watches(void) {
    clock_t end = clock();
    for(size_t i = 0; i < watches.count; i++) {
        if(get_pin(watches.items[i].id) != watches.items[i].value) {
            if(watches.items[i].clock_init) {
                double elapsed_time = (double)(end - watches.items[i].time) / (double)CLOCKS_PER_SEC;
                printf("watch \"%s\" changed (%d -> %d) | time since last update : %f sec\n", watches.items[i].name, watches.items[i].value, get_pin(watches.items[i].id), elapsed_time);
            } else {
                printf("watch \"%s\" changed (%d -> %d)\n", watches.items[i].name, watches.items[i].value, get_pin(watches.items[i].id));
            }
            watches.items[i].value = get_pin(watches.items[i].id);
            watches.items[i].clock_init = true;
            watches.items[i].time = end;
        }
    }
}

void simulate(void) {
    do {
        update_wires();
        update_buses();
        trigger_watches();
    } while(!update_gates());
}

void print_bus(bus_id_t bus) {
    for(ssize_t i = BUS_WIDTH-1; i >= 0; i--) {
        size_t nb_high = 0;
        for(size_t k = 0; k < buses.items[bus].wires[i].wires_in.count; k++) {
            nb_high += wires.items[buses.items[bus].wires[i].wires_in.items[k].value].value;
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

unsigned long get_bus(bus_id_t bus) {
    unsigned long res = 0;
    for(ssize_t i = BUS_WIDTH-1; i >= 0; i--) {
        size_t nb_high = 0;
        for(size_t k = 0; k < buses.items[bus].wires[i].wires_in.count; k++) {
            nb_high += wires.items[buses.items[bus].wires[i].wires_in.items[k].value].value;
        }
        assert((nb_high <= 1) && "bus is flickering");
        bool new_val;
        if(nb_high > 0) {
            new_val = true;
        } else {
            new_val = false;
        }
        if(new_val) {
            res |= 1 << i;
        }
    }
    return res;
}

void print_pins(pin_t* pins, size_t pin_size) {
    for(ssize_t i = pin_size-1; i >= 0; i--) {
        printf("%d ", wires.items[pins[i].value].value);
    }
    printf("\n");
}

void print_ship_stat(void) {
    printf("\nchip info:\n");
    printf("   number of NAND gates : %lu\n", gates.count);
    printf("   number of wires : %lu\n", wires.count);
    printf("   number of buses : %lu\n\n", buses.count);
}