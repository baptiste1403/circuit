#define CUTEST_IMPLEMENTATION
#include "cutest.h"

#include "gates_test.h"
#include "misc_test.h"
#include "memory_test.h"
#include "alu_test.h"
#include "controler_test.h"

int main(void) {
    run_all_tests();
    return 0;
}