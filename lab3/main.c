#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <ctype.h>
#include <stdlib.h>

#include "deque.h"
#include "sort.h"
#include "file.h"
#include "timer.h"
#include "tests.h"
#define MAX_LEN 1024

int read_numbers(Deque *original, Deque *bubble, Deque *heap) {
    char line[MAX_LEN];

    while (1) {
        printf("введите числа через пробел и нажмите Enter: ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        if (strchr(line, '\n') == NULL) {
            int character;

            while ((character = getchar()) != '\n' && character != EOF) {
            }

            printf("строка слишком длинная попробуйте ещё раз\n");
            continue;
        }

        char *cursor = line;
        int digits_counter = 0;
        int correct_str_flag = 1;

        while (*cursor != '\0') {
            while (isspace((unsigned char)*cursor)) {
                cursor++;
            }

            if (*cursor == '\0') {
                break;
            }

            char *end;
            strtod(cursor, &end);

            if (end == cursor ||
                (*end != '\0' && !isspace((unsigned char)*end))) {
                correct_str_flag = 0;
                break;
            }

            digits_counter++;
            cursor = end;
        }

        if (!correct_str_flag || digits_counter == 0) {
            printf("введите числа через пробел попробуйте ещё раз\n");
            continue;
        }

        cursor = line;

        while (*cursor != '\0') {
            while (isspace((unsigned char)*cursor)) {
                cursor++;
            }

            if (*cursor == '\0') {
                break;
            }

            char *end;
            double value = strtod(cursor, &end);

            deque_push_back(original, value);
            deque_push_back(bubble, value);
            deque_push_back(heap, value);

            cursor = end;
        }

        return 1;
    }
}


int main(int argc, char *argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        FILE *file = fopen(argv[2], "r");

        if (file == NULL) {
            printf("не удалось открыть файл\n");
        } else {
            char line[250];

            while (fgets(line, sizeof(line), file) != NULL) {
                printf("%s", line);
            }

            fclose(file);
        }

        return 0;
    }

    int choice = 0;

    Deque original;
    Deque bubble;
    Deque heap;

    deque_init(&original);
    deque_init(&bubble);
    deque_init(&heap);

    do {
        printf("\n1. ввести новую последовательность\n");
        printf("2. прочитать сохраненные результаты\n");
        printf("3. запустить тесты и замерить время\n");
        printf("4. выход\n");
        printf("ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            int character = getchar();

            if (character == EOF) {
                break;
            }

            while (character != '\n' && character != EOF) {
                character = getchar();
            }

            printf("введите номер пункта меню.\n");
            choice = 0;
            continue;
        }

        int character;

        while ((character = getchar()) != '\n' && character != EOF) {
        }

        if (choice == 1) {
            deque_free(&original);
            deque_free(&bubble);
            deque_free(&heap);

            deque_init(&original);
            deque_init(&bubble);
            deque_init(&heap);

            if (!read_numbers(&original, &bubble, &heap)) {
                break;
            }

            save_original(&original, "result.txt");

            double bubble_time = sort_time(&bubble, bubble_sort);
            double heap_time = sort_time(&heap, heap_sort);

            save_sorted(&bubble, "result.txt");

            Deque print_buffer;
            deque_init(&print_buffer);

            printf("\nисходный ряд:\n");
            while (!deque_empty(&original)) {
                double value = deque_pop_front(&original);
                printf("%g\n", value);
                deque_push_back(&print_buffer, value);
            }
            while (!deque_empty(&print_buffer)) {
                double value = deque_pop_front(&print_buffer);
                deque_push_back(&original, value);
            }

            printf("\nпосле сортировки пузырьком:\n");
            while (!deque_empty(&bubble)) {
                double value = deque_pop_front(&bubble);
                printf("%g\n", value);
                deque_push_back(&print_buffer, value);
            }
            while (!deque_empty(&print_buffer)) {
                double value = deque_pop_front(&print_buffer);
                deque_push_back(&bubble, value);
            }

            printf("\nпосле пирамидальной сортировки:\n");
            while (!deque_empty(&heap)) {
                double value = deque_pop_front(&heap);
                printf("%g\n", value);
                deque_push_back(&print_buffer, value);
            }
            while (!deque_empty(&print_buffer)) {
                double value = deque_pop_front(&print_buffer);
                deque_push_back(&heap, value);
            }

            deque_free(&print_buffer);
        
        } else if (choice == 2) {
            printf("\nсохраненные результаты:\n");

            FILE *file = fopen("result.txt", "r");

            if (file == NULL) {
                printf("не удалось открыть файл\n");
            } else {
                char line[250];

                while (fgets(line, sizeof(line), file) != NULL) {
                    printf("%s", line);
                }

                fclose(file);
            }

        } else if (choice == 3) {
            
            tests_time();

        } else if (choice != 4) {
            printf("неверный пункт меню\n");
        }

    } while (choice != 4);

    deque_free(&original);
    deque_free(&bubble);
    deque_free(&heap);

    return 0;
}