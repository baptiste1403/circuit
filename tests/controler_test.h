#include "circuit.h"
#include "controler.h"
#include "cutest.h"
#include <stdbool.h>
#include <stdlib.h>

TEST(stepper) {
    wire_id_t clock = new_pin();
    wire_id_t reset = new_pin();

    set_pin(clock, true);

    wire_id_t* steps = stepper(clock, reset);

    for(size_t i = 0; i < 7; i++) {
        if(i == 0) {
            cute_assert(get_pin(steps[i]) == true);
        } else {
            cute_assert(get_pin(steps[i]) == false);
        }
    }

    for(size_t j = 1; j < 7; j++) {
        set_pin(clock, false);
        set_pin(clock, true);

        for(size_t i = 0; i < 7; i++) {
            if(i == j) {
                cute_assert(get_pin(steps[i]) == true);
            } else {
                cute_assert(get_pin(steps[i]) == false);
            }
        }
    }

    set_pin(clock, false);
    set_pin(clock, true);

    for(size_t i = 0; i < 7; i++) {
        if(i == 6) {
            cute_assert(get_pin(steps[i]) == true);
        } else {
            cute_assert(get_pin(steps[i]) == false);
        }
    }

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