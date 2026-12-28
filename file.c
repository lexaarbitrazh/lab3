#include "file.h"
#include <stdio.h>


#define LINE_SIZE 250


int save_original(Deque *deque, char *filename) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        return 0;
    }

    Deque buffer;
    deque_init(&buffer);

    fprintf(file, "исходный ряд:\n");

    while (!deque_empty(deque)) {
        float value = deque_pop_front(deque);
        fprintf(file, "%f ", value);
        deque_push_back(&buffer, value);
    }

    while (!deque_empty(&buffer)) {
        float value = deque_pop_front(&buffer);
        deque_push_back(deque, value);
    }

    fprintf(file, "\n\n");
    fclose(file);

    return 1;
}


int save_sorted(Deque *deque, char *filename) {
    FILE *file = fopen(filename, "a");

    if (file == NULL) {
        return 0;
    }

    Deque buffer;
    deque_init(&buffer);

    fprintf(file, "отсортированный ряд:\n");

    while (!deque_empty(deque)) {
        float value = deque_pop_front(deque);
        fprintf(file, "%f ", value);
        deque_push_back(&buffer, value);
    }

    while (!deque_empty(&buffer)) {
        float value = deque_pop_front(&buffer);
        deque_push_back(deque, value);
    }

    fprintf(file, "\n");
    fclose(file);

    return 1;
}



int load_test_to_deque(Deque *deque, char *filename) {

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }

    int count;
    float value;

    if (fscanf(file, "%d", &count) != 1) {
        fclose(file);
        return 0;
    }

    for (int i = 0; i < count; i++) {

        if (fscanf(file, "%f", &value) != 1) {
            fclose(file);
            return 0;
        }

        deque_push_back(deque, value);
    }

    fclose(file);

    return 1;
}

