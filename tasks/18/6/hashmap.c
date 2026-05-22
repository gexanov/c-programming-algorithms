#define HASHMAP_EXPORTS

#include "hashmap.h"
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif
HashMap HM_Init(EqualFunc ef, HashFunc hf, int size)
{
    HashMap h;

    h.cells = (HM_Cell*)calloc(size, sizeof(HM_Cell));
    h.size = size;
    h.ef = ef;
    h.hf = hf;

    return h;
}
void HM_Destroy(HashMap *self)
{
    free(self->cells);
    self->cells = NULL;
    self->size = 0;
}

cpvoid HM_Get(const HashMap *self, cpvoid key)
{
    uint32_t hash = self->hf(key);
    int start = hash % self->size;

    for (int step = 0; step < self->size; step++) {
        int idx = (start + step) % self->size;

        if (!self->cells[idx].used)
            return NULL;

        if (self->ef(self->cells[idx].key, key))
            return self->cells[idx].value;
    }

    return NULL;
}

void HM_Set(HashMap *self, cpvoid key, cpvoid value)
{
    uint32_t hash = self->hf(key);
    int start = hash % self->size;

    for (int step = 0; step < self->size; step++) {
        int idx = (start + step) % self->size;

        if (!self->cells[idx].used) {
            self->cells[idx].key = key;
            self->cells[idx].value = value;
            self->cells[idx].used = 1;
            return;
        }

        if (self->ef(self->cells[idx].key, key)) {
            self->cells[idx].value = value;
            return;
        }
    }
}

#ifdef __cplusplus
}
#endif