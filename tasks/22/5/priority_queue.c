#include "priority_queue.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { PQ_DEFAULT_CAPACITY = 16 };

typedef struct {
    void *data;
    int priority;
    uint64_t seq;
} pq_node_t;

struct priority_queue {
    pq_node_t *items;
    size_t size;
    size_t capacity;
    size_t initial_capacity;
    bool unlimited;
    uint64_t next_seq;
};

static bool node_higher(const pq_node_t *a, const pq_node_t *b) {
    if (a->priority != b->priority) {
        return a->priority > b->priority;
    }
    return a->seq < b->seq;
}

static void node_swap(pq_node_t *a, pq_node_t *b) {
    pq_node_t tmp = *a;
    *a = *b;
    *b = tmp;
}

static void heapify_up(priority_queue_t *queue, size_t idx) {
    while (idx > 0) {
        size_t parent = (idx - 1U) / 2U;
        if (!node_higher(&queue->items[idx], &queue->items[parent])) {
            break;
        }
        node_swap(&queue->items[idx], &queue->items[parent]);
        idx = parent;
    }
}

static void heapify_down(priority_queue_t *queue, size_t idx) {
    for (;;) {
        size_t left = idx * 2U + 1U;
        size_t right = left + 1U;
        size_t best = idx;

        if (left < queue->size && node_higher(&queue->items[left], &queue->items[best])) {
            best = left;
        }
        if (right < queue->size && node_higher(&queue->items[right], &queue->items[best])) {
            best = right;
        }
        if (best == idx) {
            break;
        }
        node_swap(&queue->items[idx], &queue->items[best]);
        idx = best;
    }
}

static bool ensure_capacity(priority_queue_t *queue) {
    if (!queue->unlimited || queue->size < queue->capacity) {
        return queue->size < queue->capacity || queue->unlimited;
    }

    size_t new_capacity = (queue->capacity == 0) ? queue->initial_capacity : queue->capacity * 2U;
    if (new_capacity < queue->capacity) {
        return false;
    }
    if (new_capacity > SIZE_MAX / sizeof(queue->items[0])) {
        return false;
    }

    pq_node_t *new_items = (pq_node_t *)realloc(queue->items, new_capacity * sizeof(queue->items[0]));
    if (new_items == NULL) {
        return false;
    }

    queue->items = new_items;
    queue->capacity = new_capacity;
    return true;
}

priority_queue_t *pq_create(size_t capacity) {
    priority_queue_t *queue = (priority_queue_t *)calloc(1, sizeof(*queue));
    if (queue == NULL) {
        return NULL;
    }

    queue->unlimited = (capacity == 0);
    queue->initial_capacity = queue->unlimited ? (size_t)PQ_DEFAULT_CAPACITY : capacity;
    queue->capacity = queue->initial_capacity;

    if (queue->capacity > SIZE_MAX / sizeof(queue->items[0])) {
        free(queue);
        return NULL;
    }

    if (queue->capacity != 0) {
        queue->items = (pq_node_t *)malloc(queue->capacity * sizeof(queue->items[0]));
        if (queue->items == NULL) {
            free(queue);
            return NULL;
        }
    }

    return queue;
}

void pq_clear(priority_queue_t *queue, pq_free_func free_func) {
    if (queue == NULL) {
        return;
    }

    if (free_func != NULL) {
        for (size_t i = 0; i < queue->size; ++i) {
            free_func(queue->items[i].data);
        }
    }

    queue->size = 0;
    queue->next_seq = 0;

    if (queue->unlimited && queue->capacity != queue->initial_capacity) {
        pq_node_t *new_items = (pq_node_t *)realloc(queue->items,
                                                     queue->initial_capacity * sizeof(queue->items[0]));
        if (new_items != NULL) {
            queue->items = new_items;
            queue->capacity = queue->initial_capacity;
        }
    }
}

void pq_destroy(priority_queue_t *queue, pq_free_func free_func) {
    if (queue == NULL) {
        return;
    }
    pq_clear(queue, free_func);
    free(queue->items);
    free(queue);
}

bool pq_push(priority_queue_t *queue, void *data, int priority) {
    if (queue == NULL) {
        return false;
    }

    if (!queue->unlimited && queue->size >= queue->capacity) {
        return false;
    }

    if (queue->unlimited && queue->size >= queue->capacity && !ensure_capacity(queue)) {
        return false;
    }

    queue->items[queue->size].data = data;
    queue->items[queue->size].priority = priority;
    queue->items[queue->size].seq = queue->next_seq++;
    heapify_up(queue, queue->size);
    queue->size++;
    return true;
}

bool pq_pop(priority_queue_t *queue, void **data, int *priority) {
    if (queue == NULL || queue->size == 0) {
        return false;
    }

    if (data != NULL) {
        *data = queue->items[0].data;
    }
    if (priority != NULL) {
        *priority = queue->items[0].priority;
    }

    queue->size--;
    if (queue->size > 0) {
        queue->items[0] = queue->items[queue->size];
        heapify_down(queue, 0);
    }

    queue->items[queue->size].data = NULL;
    queue->items[queue->size].priority = 0;
    queue->items[queue->size].seq = 0;
    return true;
}

bool pq_peek(priority_queue_t *queue, void **data, int *priority) {
    if (queue == NULL || queue->size == 0) {
        return false;
    }

    if (data != NULL) {
        *data = queue->items[0].data;
    }
    if (priority != NULL) {
        *priority = queue->items[0].priority;
    }
    return true;
}

size_t pq_size(const priority_queue_t *queue) {
    return (queue == NULL) ? 0U : queue->size;
}

bool pq_is_empty(const priority_queue_t *queue) {
    return (queue == NULL) ? true : (queue->size == 0U);
}

bool pq_is_full(const priority_queue_t *queue) {
    if (queue == NULL) {
        return false;
    }
    if (queue->unlimited) {
        return false;
    }
    return queue->size >= queue->capacity;
}
