#ifndef LIST_H
#define LIST_H

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef struct Node 
{
    int value;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct
{
    Node* head;
    Node* tail;
    size_t size;
} list;

/* Основные операции со списком */
list* list_create();
void list_destroy(list* lst);

/* Добавление и удаление элементов */
bool list_push_front(list* lst, int value);
bool list_push_back(list* lst, int value);
bool list_pop_front(list* lst, int* out_val);
bool list_pop_back(list* lst, int* out_val);

/* Доступ к элементам */
int* list_at(list* lst, size_t index);
int* list_front(list* lst);
int* list_back(list* lst);

/* Поиск и манипуляции */
int list_find(list* lst, int value);
bool list_insert_at(list* lst, size_t index, int value);
bool list_remove_at(list* lst, size_t index, int* out_val);

/* Служебные функции */
size_t list_size(list* lst);
bool list_is_empty(list* lst);
void list_clear(list* lst);
void list_sort(list* lst);
void list_print(list* lst);

#endif // LIST_H
