
#include "deque.h"
#include <stdlib.h>


void deque_init(Deque *deque) {
    deque->first = NULL;
    deque->last = NULL;
}


int deque_empty(Deque *deque) {
    return deque->first == NULL;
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


void deque_free(Deque *deque) {
    while (deque->first != NULL) {
        deque_pop_front(deque);
    }
}
