#ifndef DEQUE_H
#define DEQUE_H



typedef struct Node {
    float data;
    struct Node *prev;
    struct Node *next;
} Node;


typedef struct Deque {
    Node *first;
    Node *last;
} Deque;


void deque_init(Deque *deque);
int deque_empty(Deque *deque);

void deque_push_front(Deque *deque, float value);
void deque_push_back(Deque *deque, float value);

float deque_pop_front(Deque *deque);
float deque_pop_back(Deque *deque);

void deque_free(Deque *deque);



#endif