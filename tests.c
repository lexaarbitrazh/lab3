#include <stdio.h>

#include "tests.h"
#include "deque.h"
#include "sort.h"
#include "file.h"
#include "timer.h"

void tests_time(void) {
    char *tests[] = {
        "tests_int/test_int_10.txt",
        "tests_int/test_int_100.txt",
        "tests_int/test_int_500.txt",
        "tests_int/test_int_1000.txt",
        "tests_int/test_int_2000.txt",

        "tests_float/test_float_10.txt",
        "tests_float/test_float_100.txt",
        "tests_float/test_float_500.txt",
        "tests_float/test_float_1000.txt",
        "tests_float/test_float_2000.txt"
    };

    int test_count = sizeof(tests) / sizeof(tests[0]);

    FILE *results = fopen("results.csv", "w");

    if (results == NULL) {
        printf("не удалось создать results.csv\n");
        return;
    }

    fprintf(results, "type;n;bubble_ms;heap_ms\n");

    for (int i = 0; i < test_count; i++) {
        Deque bubble;
        Deque heap;

        deque_init(&bubble);
        deque_init(&heap);

        if (!load_test(&bubble, tests[i]) ||
            !load_test(&heap, tests[i])) {
            printf("не удалось прочитать файл: %s\n", tests[i]);
            deque_free(&bubble);
            deque_free(&heap);
            continue;
        }

        int n = deque_count(&bubble);

        double bubble_time = sort_time(&bubble, bubble_sort);
        double heap_time = sort_time(&heap, heap_sort);

        printf("\nтест: %s\n", tests[i]);
        printf("пузырьковая: %.9f секунд\n", bubble_time);
        printf("пирамидальная: %.9f секунд\n", heap_time);

        if (i < 5) {
            fprintf(results, "int;%d;%d;%d\n",
                    n,
                    (int)(bubble_time * 1000.0 + 0.5),
                    (int)(heap_time * 1000.0 + 0.5));
        } else {
            fprintf(results, "float;%d;%d;%d\n",
                    n,
                    (int)(bubble_time * 1000.0 + 0.5),
                    (int)(heap_time * 1000.0 + 0.5));
        }

        deque_free(&bubble);
        deque_free(&heap);
    }

    fclose(results);
}