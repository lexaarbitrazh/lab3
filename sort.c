#include "sort.h"


void bubble_sort(Deque *deque) {
    Deque pass;
    Deque sorted;

    deque_init(&pass);
    deque_init(&sorted);

    while (!deque_empty(deque)) {
        double largest = deque_pop_front(deque);

        while (!deque_empty(deque)) {
            double next = deque_pop_front(deque);

            if (largest > next) {
                deque_push_back(&pass, next);
            } else {
                deque_push_back(&pass, largest);
                largest = next;
            }
        }

        deque_push_front(&sorted, largest);

        while (!deque_empty(&pass)) {
            double value = deque_pop_front(&pass);
            deque_push_back(deque, value);
        }
    }

    while (!deque_empty(&sorted)) {
        double value = deque_pop_front(&sorted);
        deque_push_back(deque, value);
    }
}
void split_heap_branches(Deque *heap, Deque *left, Deque *right, Deque *order) {
    Deque pending;
    deque_init(&pending);
    deque_push_back(&pending, 0.0);
    deque_push_back(&pending, 1.0);

    while (!deque_empty(heap)) {
        double side = deque_pop_front(&pending);
        Deque *branch = side == 0.0 ? left : right;
        deque_push_back(branch, deque_pop_front(heap));
        deque_push_back(order, side);
        deque_push_back(&pending, side);
        deque_push_back(&pending, side);
    }
    while (!deque_empty(&pending)) {
        deque_pop_front(&pending);
    }
}


void restore_heap(Deque *heap, int build) {
    if (deque_empty(heap)) {
        return;
    }

    double root = deque_pop_front(heap);
    if (deque_empty(heap)) {
        deque_push_front(heap, root);
        return;
    }

    Deque left;
    Deque right;
    Deque order;
    deque_init(&left);
    deque_init(&right);
    deque_init(&order);
    split_heap_branches(heap, &left, &right, &order);

    if (build) {
        restore_heap(&left, 1);
        restore_heap(&right, 1);
    }

    Deque *branch = &left;
    double child = deque_pop_front(&left);
    if (!deque_empty(&right)) {
        double other = deque_pop_front(&right);
        if (other > child || (other != other && child == child)) {
            deque_push_front(&left, child);
            branch = &right;
            child = other;
        } else {
            deque_push_front(&right, other);
        }
    }

    if (child > root || (child != child && root == root)) {
        deque_push_front(branch, root);
        root = child;
        restore_heap(branch, 0);
    } else {
        deque_push_front(branch, child);
    }

    deque_push_back(heap, root);
    while (!deque_empty(&order)) {
        double side = deque_pop_front(&order);
        Deque *source = side == 0.0 ? &left : &right;
        deque_push_back(heap, deque_pop_front(source));
    }
}


void heap_rebuild(Deque *deque) {
    restore_heap(deque, 0);
}


void heap_build(Deque *deque) {
    restore_heap(deque, 1);
}


void heap_sort(Deque *deque) {
    Deque sorted;
    deque_init(&sorted);
    heap_build(deque);

    while (!deque_empty(deque)) {
        deque_push_front(&sorted, deque_pop_front(deque));
        if (!deque_empty(deque)) {
            double last = deque_pop_back(deque);
            deque_push_front(deque, last);
            heap_rebuild(deque);
        }
    }

    while (!deque_empty(&sorted)) {
        deque_push_back(deque, deque_pop_front(&sorted));
    }
}
