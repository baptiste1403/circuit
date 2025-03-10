#include "circuit.h"
#include "controler.h"
#include "cutest.h"
#include <stdbool.h>
#include <stdlib.h>

TEST(stepper) {
    wire_id_t clock = new_pin();
    wire_id_t reset = new_pin();

    //set_pin(clock, true);

    add_watch(clock, "clock");
    add_watch(reset, "reset");

    wire_id_t* steps = stepper(clock, reset);

    add_watch(steps[0], "step1");
    add_watch(steps[1], "step2");
    add_watch(steps[2], "step3");
    add_watch(steps[3], "step4");
    add_watch(steps[4], "step5");
    add_watch(steps[5], "step6");
    add_watch(steps[6], "step7");

    for(size_t i = 0; i < 7; i++) {
        if(i == 0) {
            cute_assert(get_pin(steps[i]) == true);
        } else {
            cute_assert(get_pin(steps[i]) == false);
        }
    }

    for(size_t j = 1; j < 7; j++) {
        set_pin(clock, true);

        for(size_t i = 0; i < 7; i++) {
            if(i == j) {
                cute_assert(get_pin(steps[i]) == true);
            } else {
                cute_assert(get_pin(steps[i]) == false);
            }
        }
        set_pin(clock, false);
    }

    
    set_pin(clock, true);

    for(size_t i = 0; i < 7; i++) {
        if(i == 6) {
            cute_assert(get_pin(steps[i]) == true);
        } else {
            cute_assert(get_pin(steps[i]) == false);
        }
    }

    set_pin(clock, false);

    set_pin(reset, true);
    set_pin(reset, false);

    for(size_t i = 0; i < 7; i++) {
        if(i == 0) {
            cute_assert(get_pin(steps[i]) == true);
        } else {
            cute_assert(get_pin(steps[i]) == false);
        }
    }
}

TEST(control_unit) {
    wire_id_t clock = new_pin();
    wire_id_t clock_set = new_pin();
    wire_id_t clock_enable = new_pin();
    wire_id_t ir[BUS_WIDTH];
    for(size_t i = 0; i < BUS_WIDTH; i++) {
        ir[i] = new_pin();
    }

    wire_id_t e_bus_1;
    wire_id_t e_IAR;
    wire_id_t e_RAM;
    wire_id_t e_ACC;
    wire_id_t e_R0;
    wire_id_t e_R1;
    wire_id_t e_R2;
    wire_id_t e_R3;

    wire_id_t s_MAR;
    wire_id_t s_IAR;
    wire_id_t s_IR;
    wire_id_t s_ACC;
    wire_id_t s_RAM;
    wire_id_t s_TMP;
    wire_id_t s_R0;
    wire_id_t s_R1;
    wire_id_t s_R2;
    wire_id_t s_R3;

    wire_id_t* ALU_ops;

    set_pin(clock, true);

    control_unit(clock, clock_set, clock_enable, ir,
                  &e_bus_1, &e_IAR, &e_RAM, &e_ACC, &e_R0, &e_R1, &e_R2, &e_R3,
                  &s_MAR, &s_IAR, &s_IR, &s_ACC, &s_RAM, &s_TMP, &s_R0, &s_R1, &s_R2, &s_R3,
                  &ALU_ops);

    add_watch(clock, "clock");
    add_watch(clock_enable, "clock_enable");
    add_watch(clock_set, "clock_set");
    

    add_watch(e_bus_1, "e_bus_1");
    add_watch(e_IAR, "e_IAR");
    add_watch(e_RAM, "e_RAM");
    add_watch(e_ACC, "e_ACC");
    add_watch(e_R0, "e_R0");
    add_watch(e_R1, "e_R1");
    add_watch(e_R2, "e_R2");
    add_watch(e_R3, "e_R3");
    add_watch(s_MAR, "s_MAR");
    add_watch(s_IAR, "s_IAR");
    add_watch(s_IR, "s_IR");
    add_watch(s_ACC, "s_ACC");
    add_watch(s_TMP, "s_TMP");
    add_watch(s_R0, "s_R0");
    add_watch(s_R1, "s_R1");
    add_watch(s_R2, "s_R2");
    add_watch(s_R3, "s_R3");

    set_pin(clock_enable, true);
    set_pin(clock_set, true);

    set_pin(clock, false);
    set_pin(clock_set, false);
    set_pin(clock_enable, false);
    
    set_pin(clock, true);
    set_pin(clock_enable, true);
    set_pin(clock_set, true);

    set_pin(clock, false);
    set_pin(clock_set, false);
    set_pin(clock_enable, false);
    
    set_pin(clock, true);
    set_pin(clock_enable, true);
    set_pin(clock_set, true);
}