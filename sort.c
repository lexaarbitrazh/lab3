
#include "sort.h"


void bubble_sort(Deque *deque) {
    int n = deque_count(deque);

    for (int i = 0; i < n - 1; i++) {
        double left = deque_pop_front(deque);

        for (int j = 1; j < n; j++) {
            double right = deque_pop_front(deque);

            if (left > right) {
                deque_push_back(deque, right);
            } else {
                deque_push_back(deque, left);
                left = right;
            }
        }

        deque_push_back(deque, left);
    }
}


void heap_rebuild(Deque *deque, int start_index, int last_index) {
    int current_index = start_index;

    while (2 * current_index + 1 <= last_index) {

        int child_left_index = 2 * current_index + 1;
        int child_right_index = 2 * current_index + 2;

        int child_index = child_left_index;

        if (child_right_index <= last_index &&
            deque_get_data(deque, child_left_index) <
            deque_get_data(deque, child_right_index)) {

            child_index = child_right_index;
        }

        if (deque_get_data(deque, current_index) >=
            deque_get_data(deque, child_index)) {

            break;
        }

        deque_swap(deque, current_index, child_index);

        current_index = child_index;
    }
}


void heap_build(Deque *deque, int size) {
    for (int start_index = size / 2 - 1;
         start_index >= 0;
         start_index--) {

        heap_rebuild(deque, start_index, size - 1);
    }
}


void heap_sort(Deque *deque) {
    int size = deque_count(deque);

    heap_build(deque, size);

    for (int i = size - 1; i > 0; i--) {

        deque_swap(deque, 0, i);

        heap_rebuild(deque, 0, i - 1);
    }
}
