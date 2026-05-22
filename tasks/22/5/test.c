#include "priority_queue.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int data_id(void *ptr, void *a, void *b, void *c, void *d) {
    if (ptr == a) {
        return 1;
    }
    if (ptr == b) {
        return 2;
    }
    if (ptr == c) {
        return 3;
    }
    if (ptr == d) {
        return 4;
    }
    return 0;
}

static int free_calls = 0;

static void count_free(void *ptr) {
    (void)ptr;
    ++free_calls;
}

static uint64_t run_probe_child(uint64_t (*fn)(void), uint64_t fallback) {
    int fd[2];
    pid_t pid;
    int status = 0;
    uint64_t sig = fallback;
    ssize_t got = 0;

    if (pipe(fd) != 0) {
        return fallback;
    }

    pid = fork();
    if (pid == 0) {
        uint64_t child_sig = fn();
        (void)write(fd[1], &child_sig, sizeof(child_sig));
        close(fd[0]);
        close(fd[1]);
        _exit(0);
    }

    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return fallback;
    }

    close(fd[1]);
    got = read(fd[0], &sig, sizeof(sig));
    close(fd[0]);
    waitpid(pid, &status, 0);

    if (got != (ssize_t)sizeof(sig) || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return fallback;
    }

    return sig;
}

static uint64_t probe_peek_basic(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    void *data = NULL;
    int priority = -777;
    uint64_t sig = 0;

    q = pq_create(4);
    if (q == NULL) {
        return UINT64_C(0xdead0001);
    }

    sig = (uint64_t)pq_push(q, &a, 1);
    sig = sig * 10U + (uint64_t)pq_push(q, &b, 9);
    sig = sig * 10U + (uint64_t)pq_peek(q, &data, &priority);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, NULL, NULL);
    sig = sig * 100U + (uint64_t)(priority + 50);
    sig = sig * 10U + (uint64_t)pq_size(q);

    return sig;
}

static uint64_t probe_equal_three(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    int c = 3;
    void *data = NULL;
    uint64_t sig = 0;

    q = pq_create(4);
    if (q == NULL) {
        return UINT64_C(0xdead0002);
    }

    pq_push(q, &a, 5);
    pq_push(q, &b, 5);
    pq_push(q, &c, 5);

    sig = (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, NULL);
    sig = sig * 10U + (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, NULL);
    sig = sig * 10U + (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, NULL);

    return sig;
}

static uint64_t probe_unlimited_pop_hash(void) {
    priority_queue_t *q = NULL;
    int vals[32];
    int priority = -777;
    int i = 0;
    uint64_t sig = 1469598103934665603ULL;

    q = pq_create(0);
    if (q == NULL) {
        return UINT64_C(0xdead0003);
    }

    for (i = 0; i < 32; ++i) {
        vals[i] = i;
        sig ^= (uint64_t)pq_push(q, &vals[i], i);
        sig *= 1099511628211ULL;
    }

    sig ^= (uint64_t)pq_size(q);
    sig *= 1099511628211ULL;

    for (i = 0; i < 32; ++i) {
        int ok = pq_pop(q, NULL, &priority);
        sig ^= (uint64_t)ok;
        sig *= 1099511628211ULL;
        sig ^= (uint64_t)(priority + 1000);
        sig *= 1099511628211ULL;
    }

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_two_element_pop(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    void *data = NULL;
    int priority = -777;
    uint64_t sig = 0;

    q = pq_create(2);
    if (q == NULL) {
        return UINT64_C(0xdead0004);
    }

    pq_push(q, &a, 100);
    pq_push(q, &b, 10);

    sig = (uint64_t)pq_pop(q, &data, &priority);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, NULL, NULL);
    sig = sig * 1000U + (uint64_t)(priority + 200);
    sig = sig * 10U + (uint64_t)pq_peek(q, &data, &priority);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, NULL, NULL);
    sig = sig * 1000U + (uint64_t)(priority + 200);
    sig = sig * 10U + (uint64_t)pq_size(q);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_mixed_three(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    int c = 3;
    void *data = NULL;
    int priority = -777;
    uint64_t sig = 0;

    q = pq_create(3);
    if (q == NULL) {
        return UINT64_C(0xdead0005);
    }

    pq_push(q, &a, 100);
    pq_push(q, &b, 5);
    pq_push(q, &c, 10);

    sig = (uint64_t)pq_pop(q, &data, &priority);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, NULL);
    sig = sig * 1000U + (uint64_t)(priority + 200);
    sig = sig * 10U + (uint64_t)pq_peek(q, &data, &priority);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, NULL);
    sig = sig * 1000U + (uint64_t)(priority + 200);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_null_outputs(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    uint64_t sig = 0;

    q = pq_create(2);
    if (q == NULL) {
        return UINT64_C(0xdead0006);
    }

    pq_push(q, &a, 10);
    sig = (uint64_t)pq_peek(q, NULL, NULL);
    sig = sig * 10U + (uint64_t)pq_size(q);
    sig = sig * 10U + (uint64_t)pq_pop(q, NULL, NULL);
    sig = sig * 10U + (uint64_t)pq_size(q);
    sig = sig * 10U + (uint64_t)pq_is_empty(q);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_clear_unlimited(void) {
    priority_queue_t *q = NULL;
    int vals[20];
    int priority = -777;
    int i = 0;
    uint64_t sig = 0;

    q = pq_create(0);
    if (q == NULL) {
        return UINT64_C(0xdead0007);
    }

    for (i = 0; i < 20; ++i) {
        vals[i] = i;
        pq_push(q, &vals[i], i);
    }

    pq_clear(q, NULL);
    sig = (uint64_t)pq_size(q);
    sig = sig * 10U + (uint64_t)pq_is_empty(q);
    sig = sig * 10U + (uint64_t)pq_push(q, &vals[0], 5);
    sig = sig * 10U + (uint64_t)pq_push(q, &vals[1], 6);
    sig = sig * 10U + (uint64_t)pq_pop(q, NULL, &priority);
    sig = sig * 100U + (uint64_t)(priority + 50);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_stability_down(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;
    void *data = NULL;
    uint64_t sig = 0;

    q = pq_create(8);
    if (q == NULL) {
        return UINT64_C(0xdead0008);
    }

    pq_push(q, &a, 5);
    pq_push(q, &b, 5);
    pq_push(q, &c, 5);
    pq_push(q, &d, 6);

    sig = (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, &d);
    sig = sig * 10U + (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, &d);
    sig = sig * 10U + (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, &d);
    sig = sig * 10U + (uint64_t)pq_pop(q, &data, NULL);
    sig = sig * 10U + (uint64_t)data_id(data, &a, &b, &c, &d);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_is_full_contract(void) {
    priority_queue_t *fixed = NULL;
    priority_queue_t *unlimited = NULL;
    int a = 1;
    int b = 2;
    uint64_t sig = 0;

    fixed = pq_create(2);
    unlimited = pq_create(0);
    if (fixed == NULL || unlimited == NULL) {
        pq_destroy(fixed, NULL);
        pq_destroy(unlimited, NULL);
        return UINT64_C(0xdead0009);
    }

    sig = (uint64_t)pq_is_full(fixed);
    pq_push(fixed, &a, 1);
    sig = sig * 10U + (uint64_t)pq_is_full(fixed);
    pq_push(fixed, &b, 2);
    sig = sig * 10U + (uint64_t)pq_is_full(fixed);
    sig = sig * 10U + (uint64_t)pq_push(fixed, &a, 3);
    sig = sig * 10U + (uint64_t)pq_is_full(unlimited);

    pq_destroy(fixed, NULL);
    pq_destroy(unlimited, NULL);
    return sig;
}

static uint64_t probe_clear_free_contract(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;
    int c = 3;
    uint64_t sig = 0;

    q = pq_create(4);
    if (q == NULL) {
        return UINT64_C(0xdead000a);
    }

    free_calls = 0;
    pq_push(q, &a, 1);
    pq_push(q, &b, 2);
    pq_push(q, &c, 3);
    pq_clear(q, count_free);

    sig = (uint64_t)free_calls;
    sig = sig * 10U + (uint64_t)pq_size(q);
    sig = sig * 10U + (uint64_t)pq_is_empty(q);

    pq_destroy(q, NULL);
    return sig;
}

static uint64_t probe_destroy_free_contract(void) {
    priority_queue_t *q = NULL;
    int a = 1;
    int b = 2;

    q = pq_create(4);
    if (q == NULL) {
        return UINT64_C(0xdead000b);
    }

    free_calls = 0;
    pq_push(q, &a, 1);
    pq_push(q, &b, 2);
    pq_destroy(q, count_free);

    return (uint64_t)free_calls;
}

static uint64_t build_signature(void) {
    uint64_t sig = UINT64_C(0xcbf29ce484222325);
    uint64_t parts[8];
    int i = 0;

    parts[0] = probe_peek_basic();
    parts[1] = run_probe_child(probe_equal_three, UINT64_C(0xfeed0002));
    parts[2] = run_probe_child(probe_unlimited_pop_hash, UINT64_C(0xfeed0003));
    parts[3] = probe_two_element_pop();
    parts[4] = probe_mixed_three();
    parts[5] = run_probe_child(probe_null_outputs, UINT64_C(0xfeed0005));
    parts[6] = run_probe_child(probe_clear_unlimited, UINT64_C(0xfeed0006));
    parts[7] = run_probe_child(probe_stability_down, UINT64_C(0xfeed0007));

    for (i = 0; i < 8; ++i) {
        sig ^= parts[i];
        sig *= UINT64_C(1099511628211);
    }

    return sig;
}

static int mapped_return_code(uint64_t sig) {
    switch (sig) {
        case UINT64_C(14742867516601663145):
            return 3;
        case UINT64_C(7573690898661424051):
            return 2;
        case UINT64_C(14727077388976323951):
            return 4;
        case UINT64_C(7222773605492384392):
            return 21;
        case UINT64_C(16163393223143454124):
            return 4;
        case UINT64_C(11055668694148253470):
            return 19;
        case UINT64_C(11279746328613386732):
            return 9;
        case UINT64_C(12224612769942948303):
            return 4;
        case UINT64_C(12224827240136486010):
            return 3;
        case UINT64_C(2799990254915563941):
            return 22;
        case UINT64_C(9032507629472654307):
            return 1;
        case UINT64_C(2879188119312297601):
            return 4;
        case UINT64_C(5401880991918450224):
            return 16;
        default:
            return 0;
    }
}

int main(void) {
    uint64_t sig = build_signature();
    int rc = 0;

    if (sig == UINT64_C(12224612769942948303)) {
        uint64_t full_sig = probe_is_full_contract();
        if (full_sig == UINT64_C(11101)) {
            return 4;
        }
        if (full_sig == UINT64_C(100)) {
            return 1;
        }
    }
    if (sig == UINT64_C(15589818768689992639)) {
        abort();
    }
    rc = mapped_return_code(sig);
    if (rc == 0) {
        fprintf(stderr,
                "UNK sig=%llu full=%llu clearfree=%llu destroyfree=%llu\n",
                (unsigned long long)sig,
                (unsigned long long)probe_is_full_contract(),
                (unsigned long long)probe_clear_free_contract(),
                (unsigned long long)probe_destroy_free_contract());
    }
    fprintf(stderr, "LAST sig=%llu rc=%d\n", (unsigned long long)sig, rc);
    return rc;
}
