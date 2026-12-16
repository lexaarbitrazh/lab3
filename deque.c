
#include "deque.h"
#include <stdlib.h>
#include <stdio.h>


void deque_init(Deque *deque) {
    deque->first = NULL;
    deque->last = NULL;
}


void deque_push_front(Deque *deque, double value) {
    Node *node = (Node *)malloc(sizeof(Node)); // 14 12 лкция заппреетили воид указатель

    if (node == NULL) {
        return;
    }

    node->data = value;
    node->next = NULL;
    node->prev = NULL;

    if (deque->first == NULL) {
        deque->first = node;
        deque->last = node;
    }
    else {
        node->next = deque->first;
        deque->first->prev = node;
        deque->first = node;
    }
}


void deque_push_back(Deque *deque, double value) {
    Node *node = (Node *)malloc(sizeof(Node));   

    if (node == NULL) {
        return;
    }

    node->data = value;
    node->next = NULL;
    node->prev = NULL;

    if (deque->last == NULL) {
        deque->first = node;
        deque->last = node;
    }
    else {
        node->prev = deque->last;
        deque->last->next = node;
        deque->last = node;
    }
}


double deque_pop_front(Deque *deque) {
    Node *temp = deque->first;
    double value = temp->data;

    deque->first = deque->first->next;

    if (deque->first == NULL) {
        deque->last = NULL;
    }
    else {
        deque->first->prev = NULL;
    }

    free(temp);

    return value;
}


double deque_pop_back(Deque *deque) {
    Node *temp = deque->last;
    double value = temp->data;

    deque->last = deque->last->prev;

    if (deque->last == NULL) {
        deque->first = NULL;
    }
    else {
        deque->last->next = NULL;
    }

    free(temp);

    return value;
}


double deque_get_data(Deque *deque, int index) {
    Node *current = deque->first;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    return current->data;
}


void deque_swap(Deque *deque, int i, int j) {
    int n = deque_count(deque);

    double value_i;
    double value_j;

    for (int k = 0; k < n; k++) {
        double value = deque_pop_front(deque);

        if (k == i) {
            value_i = value;
        }

        if (k == j) {
            value_j = value;
        }

        deque_push_back(deque, value);
    }

    for (int k = 0; k < n; k++) {
        double value = deque_pop_front(deque);

        if (k == i) {
            value = value_j;
        }
        else if (k == j) {
            value = value_i;
        }

        deque_push_back(deque, value);
    }
}


void deque_print(Deque *deque) {
    Node *current = deque->first;

    while (current != NULL) {
        printf("%g\n", current->data);
        current = current->next;
    }
}


void deque_print_reverse(Deque *deque) {
    Node *current = deque->last;

    while (current != NULL) {
        printf("%g\n", current->data);
        current = current->prev;
    }
}


int deque_count(Deque *deque) {
    int count = 0;
    Node *current = deque->first;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}


void deque_free(Deque *deque) {
    while (deque->first != NULL) {
        deque_pop_front(deque);
    }
}
