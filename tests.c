#include <stdio.h>

#include "tests.h"
#include "deque.h"
#include "sort.h"
#include "file.h"
#include "timer.h"

#define SIZE_1 1000
#define SIZE_2 2000
#define SIZE_3 3000
#define SIZE_4 4000
#define SIZE_5 5000
#define SIZE_6 6000
#define SIZE_7 7000
#define SIZE_8 8000
#define SIZE_9 9000
#define SIZE_10 10000

#define SEC_TO_MS 1000.0
#define ROUND_UP 0.5
#define NUMBER_OF_TESTS_OF_NUMERIC_TYPE 10


void tests_time(void) {

    char *tests[] = {
        "tests_int/test_int_1000.txt",
        "tests_int/test_int_2000.txt",
        "tests_int/test_int_3000.txt",
        "tests_int/test_int_4000.txt",
        "tests_int/test_int_5000.txt",
        "tests_int/test_int_6000.txt",
        "tests_int/test_int_7000.txt",
        "tests_int/test_int_8000.txt",
        "tests_int/test_int_9000.txt",
        "tests_int/test_int_10000.txt",

        "tests_float/test_float_1000.txt",
        "tests_float/test_float_2000.txt",
        "tests_float/test_float_3000.txt",
        "tests_float/test_float_4000.txt",
        "tests_float/test_float_5000.txt",
        "tests_float/test_float_6000.txt",
        "tests_float/test_float_7000.txt",
        "tests_float/test_float_8000.txt",
        "tests_float/test_float_9000.txt",
        "tests_float/test_float_10000.txt"
    };

    int sizes[] = {
        SIZE_1, SIZE_2, SIZE_3, SIZE_4, SIZE_5,
        SIZE_6, SIZE_7, SIZE_8, SIZE_9, SIZE_10
    };

    int test_count = sizeof(tests) / sizeof(tests[0]);

    FILE *results = fopen("results.csv", "w");

    if (results == NULL) {
        return;
    }

    fprintf(results, "type;n;bubble_ms;heap_ms\n");

    for (int i = 0; i < test_count; i++) {
        Deque bubble;
        Deque heap;

        deque_init(&bubble);
        deque_init(&heap);

        if (!load_test_to_deque(&bubble, tests[i]) ||
            !load_test_to_deque(&heap, tests[i])) {
            deque_free(&bubble);
            deque_free(&heap);
            continue;
        }

        double bubble_time = sort_time(&bubble, bubble_sort);
        double heap_time = sort_time(&heap, heap_sort);

        //printf("\nтест: %s\n", tests[i]);
        //printf("пузырьковая: %.9f секунд\n", bubble_time);
        //printf("пирамидальная: %.9f секунд\n", heap_time);

        if (i < NUMBER_OF_TESTS_OF_NUMERIC_TYPE) {
            fprintf(results, "int;%d;%d;%d\n",
                    sizes[i],
                    (int)(bubble_time * SEC_TO_MS + ROUND_UP), //окугление до большего
                    (int)(heap_time * SEC_TO_MS + ROUND_UP));
        } else {
            fprintf(results, "float;%d;%d;%d\n",
                    sizes[i - NUMBER_OF_TESTS_OF_NUMERIC_TYPE],
                    (int)(bubble_time * SEC_TO_MS + ROUND_UP),
                    (int)(heap_time * SEC_TO_MS + ROUND_UP));
        }

        deque_free(&bubble);
        deque_free(&heap);
    }

    fclose(results);
}