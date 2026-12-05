#include "deque.h"
#include <stdlib.h>
#include <stdio.h>


void deque_init(Deque *deque){
    deque->first = NULL;
    deque->last = NULL;
}


void deque_push_front(Deque *deque, double value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return;
    }

    node->data = value;
    node->next = NULL;
    node->prev = NULL;

    if (deque->first == NULL) {
        deque->first = node;
        deque->last = node;
    } else {
        node->next = deque->first;
        deque->first->prev = node;
        deque->first = node;
    }
}

    
void deque_push_back(Deque *deque, double value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return;
    }

    node->data = value;
    node->next = NULL;
    node->prev = NULL;

    if (deque->last == NULL){
        deque->first = node;
        deque->last = node;
    } else {
        node->prev = deque->last;
        deque->last->next = node;
        deque->last = node;
    }
}


void deque_pop_front(Deque *deque){

    if (deque->first == NULL) {
        return;
    }

    Node *temp = deque->first;

    deque->first = deque->first->next;

    if (deque->first == NULL){
        deque->last = NULL;
    }
    else {
        deque->first->prev = NULL;
    }

    free(temp);
}


void deque_pop_back(Deque *deque){

    if (deque->last == NULL){
        return;
    }

    Node *temp = deque->last;

    deque->last = deque->last->prev;

    if (deque->last == NULL){
        deque->first = NULL;
    } else {
        deque->last->next = NULL;
    }

    free(temp);
}


int deque_count(Deque *deque){
    int count = 0;
    Node *current = deque->first;

    while (current != NULL){
        count ++;
        current = current->next;
    }

    return count;
}


void deque_print(Deque *deque){
    Node *current = deque->first;
    
    while (current != NULL){
        printf("%g\n", current->data);
        current = current->next;
    }
}


void deque_print_reverse(Deque *deque){
    Node *current = deque->last;
    
    while (current != NULL){
        printf("%g\n", current->data);
        current = current->prev;
    }
}


void deque_free(Deque *deque) {
    while (deque->first != NULL) {
        deque_pop_front(deque);
    }
}