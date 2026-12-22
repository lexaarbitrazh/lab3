#include <stdio.h>
#include <windows.h>

#include "tests.h"
#include "deque.h"
#include "sort.h"
#include "file.h"
#include "timer.h"

void tests_time(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    char *tests[] = {
        "tests_int/test_int_10.txt",
        "tests_int/test_int_100.txt",
        "tests_int/test_int_500.txt",
        "tests_int/test_int_1000.txt",
        "tests_int/test_int_2000.txt",
        "tests_int/test_int_5000.txt",
        "tests_int/test_int_10000.txt",

        "tests_float/test_float_10.txt",
        "tests_float/test_float_100.txt",
        "tests_float/test_float_500.txt",
        "tests_float/test_float_1000.txt",
        "tests_float/test_float_2000.txt",
        "tests_float/test_float_5000.txt",
        "tests_float/test_float_10000.txt"
    };

    int test_count = sizeof(tests) / sizeof(tests[0]);

    FILE *results = fopen("results.csv", "w");

    if (results == NULL) {
        return;
    }

    fprintf(results, "type;bubble_ms;heap_ms\n");

    for (int i = 0; i < test_count; i++) {
        Deque bubble;
        Deque heap;

        deque_init(&bubble);
        deque_init(&heap);

        if (!load_test(&bubble, tests[i]) ||
            !load_test(&heap, tests[i])) {
            deque_free(&bubble);
            deque_free(&heap);
            continue;
        }

        double bubble_time = sort_time(&bubble, bubble_sort);
        double heap_time = sort_time(&heap, heap_sort);

        //printf("\nтест: %s\n", tests[i]);
        //printf("пузырьковая: %.9f секунд\n", bubble_time);
        //printf("пирамидальная: %.9f секунд\n", heap_time);

        if (i < 7) {
            fprintf(results, "int;%d;%d\n",
                    (int)(bubble_time * 1000.0 + 0.5),
                    (int)(heap_time * 1000.0 + 0.5));
        } else {
            fprintf(results, "float;%d;%d\n",
                    (int)(bubble_time * 1000.0 + 0.5),
                    (int)(heap_time * 1000.0 + 0.5));
        }
        deque_free(&bubble);
        deque_free(&heap);
    }

    fclose(results);
}