#include "timer.h"
#include <time.h>

double sort_time(Deque *deque, void (*sort_function)(Deque *)) {

    clock_t start = clock();

    sort_function(deque);

    clock_t end = clock();

    return (double)(end - start)  / CLOCKS_PER_SEC;
}