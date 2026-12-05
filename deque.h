typedef struct Node{
    double data;
    struct Node *prev;
    struct Node *next;
} Node;


typedef struct Deque{
    Node *first;
    Node *last;
} Deque;


void deque_init(Deque *deque);

void deque_push_front(Deque *deque, double value);
void deque_push_back(Deque *deque, double value);

void deque_pop_front(Deque *deque);
void deque_pop_back(Deque *deque);

void deque_print(Deque *deque);
void deque_print_reverse(Deque *deque);

int deque_count(Deque *deque);

void deque_free(Deque *deque);