#ifndef FILE_H
#define FILE_H

#include "deque.h"

int save_original(Deque *deque, char *filename);

int save_sorted(Deque *deque, char *filename);

int load_test(Deque *deque, char *filename);

#endif