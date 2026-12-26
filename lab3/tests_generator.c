#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_file(char *filename, int n, int m, int M, int floats) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        //printf("не удалось создать файл: %s\n", filename);
        return;
    }

    fprintf(file, "%d\n", n);

    for (int i = 0; i < n; i++) {
        if (floats == 1) {
            int value = rand() % ((M - m) * 100 + 1) + m * 100;
            fprintf(file, "%.2f ", value / 100.0);
        } else {
            int value = rand() % (M - m + 1) + m;
            fprintf(file, "%d ", value);
        }
    }

    fprintf(file, "\n");
    fclose(file);
}

int main(void) {
    srand((unsigned int)time(NULL));

    generate_file("tests_int/test_int_1000.txt", 1000, -100, 100, 0);
    generate_file("tests_int/test_int_2000.txt", 2000, -100, 100, 0);
    generate_file("tests_int/test_int_3000.txt", 3000, -100, 100, 0);
    generate_file("tests_int/test_int_4000.txt", 4000, -100, 100, 0);
    generate_file("tests_int/test_int_5000.txt", 5000, -100, 100, 0);
    generate_file("tests_int/test_int_6000.txt", 6000, -100, 100, 0);
    generate_file("tests_int/test_int_7000.txt", 7000, -100, 100, 0);
    generate_file("tests_int/test_int_8000.txt", 8000, -100, 100, 0);
    generate_file("tests_int/test_int_9000.txt", 9000, -100, 100, 0);
    generate_file("tests_int/test_int_10000.txt", 10000, -100, 100, 0);

    generate_file("tests_float/test_float_1000.txt", 1000, -100, 100, 1);
    generate_file("tests_float/test_float_2000.txt", 2000, -100, 100, 1);
    generate_file("tests_float/test_float_3000.txt", 3000, -100, 100, 1);
    generate_file("tests_float/test_float_4000.txt", 4000, -100, 100, 1);
    generate_file("tests_float/test_float_5000.txt", 5000, -100, 100, 1);
    generate_file("tests_float/test_float_6000.txt", 6000, -100, 100, 1);
    generate_file("tests_float/test_float_7000.txt", 7000, -100, 100, 1);
    generate_file("tests_float/test_float_8000.txt", 8000, -100, 100, 1);
    generate_file("tests_float/test_float_9000.txt", 9000, -100, 100, 1);
    generate_file("tests_float/test_float_10000.txt", 10000, -100, 100, 1);

    return 0;
}