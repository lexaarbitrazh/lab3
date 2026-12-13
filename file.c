#include "file.h"
#include <stdio.h>


#define LINE_SIZE 250


int save_original(Deque *deque, char *filename) {

    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        return 0;
    }

    int n = deque_count(deque);

    fprintf(file, "исходный ряд:\n");

    for (int i = 0; i < n; i++) {
        fprintf(file, "%g ", deque_get_data(deque, i));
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

    int n = deque_count(deque);

    fprintf(file, "отсортированный ряд:\n");

    for (int i = 0; i < n; i++) {
        fprintf(file, "%g ", deque_get_data(deque, i));
    }

    fprintf(file, "\n");

    fclose(file);

    return 1;
}


int read_result(char *filename) {

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }

    char line[LINE_SIZE];

    while (fgets(line, LINE_SIZE, file) != NULL) {
        printf("%s", line);
    }

    fclose(file);

    return 1;
}