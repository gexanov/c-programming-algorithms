#include "list.h"

list* list_create() 
{
    list* lst = (list*)malloc(sizeof(list));
    lst->head = NULL;
    lst->tail = NULL;
    lst->size = 0;
    return lst;
}
void list_destroy(list* lst) 
{
    list_clear(lst);
    free(lst);
}
void list_clear(list* lst)
{
    Node* current = lst->head;
    while(current)
    {
        Node* nest = current->next;
        free(current);
        current = nest;
    }
    lst->head = NULL;
    lst->tail = NULL;
    lst->size = 0;
}
bool list_push_front(list* lst, int value)
{
    Node* new_node = malloc(sizeof(Node));
    new_node->value = value;
    new_node->next = lst->head;
    new_node->prev = NULL;
    if (lst->head != NULL) {
        lst->head->prev = new_node;
    }
    lst->head = new_node;
    if (lst->tail == NULL) {
        lst->tail = new_node;
    }
    lst->size++;
    return 1;
}

bool list_push_back(list* lst, int value)
{
    Node* new_node = malloc(sizeof(Node));
    new_node->value = value;
    new_node->prev = lst->tail;
    new_node->next = NULL;
    if (lst->tail != NULL) {
        lst->tail->next = new_node;
    }
    lst->tail = new_node;
    if (lst->head == NULL) {
        lst->head = new_node;
    }
    lst->size++;
    return 1;
}

bool list_pop_front(list* lst, int* out_val)
{
    if (lst->head == NULL) {
        return 0;
    }
    Node* old_head = lst->head;
    *out_val = old_head->value;
    lst->head = old_head->next;
    if (lst->head != NULL) {
        lst->head->prev = NULL;
    } else {
        lst->tail = NULL;
    }
    free(old_head);
    lst->size--;
    return 1;
}
bool list_pop_back(list* lst, int* out_val)
{
    if (lst->tail == NULL) {
        return 0;
    }
    Node* old_tail = lst->tail;
    *out_val = old_tail->value;
    lst->tail = old_tail->prev;
    if (lst->tail != NULL) {
        lst->tail->next = NULL;
    } else {
        lst->head = NULL; // Список стал пустым
    }
    free(old_tail);
    lst->size--;
    return 1;
}
int* list_at(list* lst, size_t index)
{
    if (index >= lst->size) {
        return NULL;
    }
    Node* current;
    if (index < lst->size / 2) {
        current = lst->head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
    } else {
        current = lst->tail;
        for (size_t i = lst->size - 1; i > index; i--) {
            current = current->prev;
        }
    }
    return &current->value;
}

// Вспомогательная функция для получения узла по индексу
static Node* list_at_node(list* lst, size_t index)
{
    if (index >= lst->size) {
        return NULL;
    }
    Node* current;
    if (index < lst->size / 2) {
        current = lst->head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
    } else {
        current = lst->tail;
        for (size_t i = lst->size - 1; i > index; i--) {
            current = current->prev;
        }
    }
    return current;
}

int* list_front(list* lst)
{
    if (lst->head == NULL) {
        return NULL;
    }
    return &lst->head->value;
}

int* list_back(list* lst)
{
    if (lst->tail == NULL) {
        return NULL;
    }
    return &lst->tail->value;
}

int list_find(list* lst, int value)
{
    Node* cur = lst->head;
    int index = 0;
    while (cur != NULL)
    {
        if (cur->value == value) return index;
        cur = cur->next;
        index++;
    }
    return -1;
}

bool list_insert_at(list* lst, size_t index, int value)
{
    if (index > lst->size) {
        return false;
    }
    if (index == 0) {
        return list_push_front(lst, value);
    }
    if (index == lst->size) {
        return list_push_back(lst, value);
    }
    Node* new_node = malloc(sizeof(Node));
    if (!new_node) return false;
    
    new_node->value = value;
    Node* next_node = list_at_node(lst, index);
    if (!next_node) {
        free(new_node);
        return false;
    }
    
    Node* prev_node = next_node->prev;
    if (!prev_node) {
        free(new_node);
        return false;
    }
    
    new_node->next = next_node;
    new_node->prev = prev_node;
    prev_node->next = new_node;
    next_node->prev = new_node;
    
    lst->size++;
    return true;
}

bool list_remove_at(list* lst, size_t index, int* out_val)
{
    if (index >= lst->size) {
        return false;
    }
    if (index == 0) {
        return list_pop_front(lst, out_val);
    }
    if (index == lst->size - 1) {
        return list_pop_back(lst, out_val);
    }
    Node* target_node = list_at_node(lst, index);
    if (!target_node) {
        return false;
    }
    
    *out_val = target_node->value;
    
    Node* prev_node = target_node->prev;
    Node* next_node = target_node->next;
    
    if (prev_node && next_node) {
        prev_node->next = next_node;
        next_node->prev = prev_node;
    }
    
    free(target_node);
    lst->size--;
    return true;
}

size_t list_size(list* lst)
{
    return lst->size;
}
bool list_is_empty(list* lst)
{
    return lst->size == 0;
}

void list_sort(list* lst)
{
    if (lst->size < 2) {
        return;
    }
    for (Node* i = lst->head; i != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (i->value > j->value) {
                int temp = i->value;
                i->value = j->value;
                j->value = temp;
            }
        }
    }
}
void list_print(list* lst)
{
    Node* current = lst->head;
    printf("[");
    while (current) {
        printf("%d", current->value);
        if (current->next) {
            printf(", ");
        }
        current = current->next;
    }
    printf("]\n");
}