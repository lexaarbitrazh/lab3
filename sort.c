#include "sort.h"


void bubble_sort(Deque *deque) {
    Deque pass;  // тут остатки дека кроме максимального 
    Deque sorted;  // максимальные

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


void split_heap_branches(Deque *heap, Deque *left, Deque *right, Deque *order) {   //делим кучу на левую и правую ветвь бранч
    Deque pending;//  в ожидании    хранит указание какую ветвь использовать                     корень забрали в рестор хип
    deque_init(&pending);
    deque_push_back(&pending, 0.0); // принадлеж левой
    deque_push_back(&pending, 1.0); // правой

    while (!deque_empty(heap)) {
        double side = deque_pop_front(&pending);
        Deque *branch = side == 0.0 ? left : right;
        deque_push_back(branch, deque_pop_front(heap));
        deque_push_back(order, side);   //в ордер порядок 0 1 0 0 1 1 для обр сборки история распределения

        deque_push_back(&pending, side);
                                          //потому что 2 ребенка    для распределения 
        deque_push_back(&pending, side);
    }

    deque_free(&pending);
}


void restore_heap(Deque *heap, int build) { //восст св-ва максимальной кучи
                                            //в корне макс    а дети не больше родителей и 
                                            //лев и прав поддеревья - кучи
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

    if (build) {    // билд это режим как чиним  1 - строим всю пирамиду снизу вверх
        restore_heap(&left, 1);//                0 - проталкиваем измененный элемент сверху вниз                                                                
                                //рекурсивно чинил левую и правую ветки
        restore_heap(&right, 1);
    }

    Deque *branch = &left;                                          //если правый ребёнок больше мы
    double child = deque_pop_front(&left);                          //возвращаем левого ребёнка обратно в left
    if (!deque_empty(&right)) {                                     //переключаем бранч на райт
        double other = deque_pop_front(&right);                     //записываем правого ребёнка в чайлд
        if (other > child) {
            deque_push_front(&left, child);
            branch = &right;
            child = other;
        } else {
            deque_push_front(&right, other);
        }
    }

    if (child > root) {
        deque_push_front(branch, root);
        root = child;                    // корень в ветвь а корень теперь бОльший ребенок
        restore_heap(branch, 0);         
    } else {
        deque_push_front(branch, child);
    }


    deque_push_back(heap, root);
    while (!deque_empty(&order)) {
        double side = deque_pop_front(&order);      //  восстановили хип с св-вом макс кучи
        Deque *source = side == 0.0 ? &left : &right;
        deque_push_back(heap, deque_pop_front(source));
    }
}


void heap_rebuild(Deque *deque) {
    restore_heap(deque, 0);            //восст уже сущ кучу после изменения корня
}


void heap_build(Deque *deque) {
    restore_heap(deque, 1);         //строим кучу из элементов
}


void heap_sort(Deque *deque) {
    Deque sorted;
    deque_init(&sorted);
    heap_build(deque);

    while (!deque_empty(deque)) {
        deque_push_front(&sorted, deque_pop_front(deque));
        if (!deque_empty(deque)) {
            double last = deque_pop_back(deque);
            deque_push_front(deque, last);       //удаляем корень и ставим не его место последний элемент
            heap_rebuild(deque);                 // а сам корень в сортед
        }
    }

    while (!deque_empty(&sorted)) {
        deque_push_back(deque, deque_pop_front(&sorted));
    }
}
