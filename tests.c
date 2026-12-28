#include <stdio.h>

#include "tests.h"
#include "deque.h"
#include "sort.h"
#include "file.h"
#include "timer.h"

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

    int sizes[] = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};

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

        if (i < 10) {
            fprintf(results, "int;%d;%d;%d\n",
                    sizes[i],
                    (int)(bubble_time * 1000.0 + 0.5), //окугление до большего
                    (int)(heap_time * 1000.0 + 0.5));
        } else {
            fprintf(results, "float;%d;%d;%d\n",
                    sizes[i - 10],
                    (int)(bubble_time * 1000.0 + 0.5),
                    (int)(heap_time * 1000.0 + 0.5));
        }

        deque_free(&bubble);
        deque_free(&heap);
    }

    fclose(results);
}