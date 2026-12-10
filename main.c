#include <stdio.h>
#include "deque.h"
#include "sort.h"

int main(void) {
    int count;
    double value;

    Deque original;
    Deque bubble;
    Deque heap;

    deque_init(&original);
    deque_init(&bubble);
    deque_init(&heap);

    printf("кол во чисел: ");
    scanf("%d", &count);

    printf("введите числа через пробел: ");
    for (int i = 0; i < count; i++) {
        scanf("%lf", &value);
        deque_push_back(&original, value);
        deque_push_back(&bubble, value);
        deque_push_back(&heap, value);
    }

    bubble_sort(&bubble);
    heap_sort(&heap);

    printf("\nисходный массив:\n");
    deque_print(&original);

    printf("\nпосле сортировки пузырьком:\n");
    deque_print(&bubble);

    printf("\nпосле пирамидальной сортировки:\n");
    deque_print(&heap);

    deque_free(&original);
    deque_free(&bubble);
    deque_free(&heap);

    return 0;
}