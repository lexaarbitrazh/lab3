#ifndef DEQUE_H
#define DEQUE_H



typedef struct Node {
    double data;
    struct Node *prev;
    struct Node *next;
} Node;


typedef struct Deque {
    Node *first;
    Node *last;
} Deque;


void deque_init(Deque *deque);
int deque_empty(Deque *deque);

void deque_push_front(Deque *deque, double value);
void deque_push_back(Deque *deque, double value);

double deque_pop_front(Deque *deque);
double deque_pop_back(Deque *deque);

void deque_free(Deque *deque);



#endif