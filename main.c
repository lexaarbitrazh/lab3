#include <stdio.h>
#include "deque.h"
#include "sort.h"
#include "file.h"
#include <windows.h>

int main(void) {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    int count;
    double value;

    Deque original;
    Deque bubble;
    Deque heap;

    deque_init(&original);
    deque_init(&bubble);
    deque_init(&heap);

    do {
        printf("\n1. ввести новую последовательность\n");
        printf("2. прочитать сохраненные результаты\n");
        printf("3. выход\n");
        printf("ваш выбор: ");

        scanf("%d", &choice);

        if (choice == 1) {

            printf("кол-во чисел: ");
            scanf("%d", &count);

            printf("введите числа через пробел: ");

            for (int i = 0; i < count; i++) {
                scanf("%lf", &value);
                deque_push_back(&original, value);
                deque_push_back(&bubble, value);
                deque_push_back(&heap, value);
            }

            save_original(&original, "result.txt");

            bubble_sort(&bubble);
            heap_sort(&heap);

            save_sorted(&bubble, "result.txt");

            printf("\nисходный ряд:\n");
            deque_print(&original);

            printf("\nпосле сортировки пузырьком:\n");
            deque_print(&bubble);

            printf("\nпосле пирамидальной сортировки:\n");
            deque_print(&heap);

            deque_free(&original);
            deque_free(&bubble);
            deque_free(&heap);
        }

        else if (choice == 2) {

            printf("\nсохраненные результаты:\n");

            if (!read_result("result.txt")) {
                printf("не удалось открыть файл.\n");
            }
        }

        else if (choice != 3) {
            printf("неверный пункт меню.\n");
        }

    } while (choice != 3);

    return 0;
}