#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} blake2s_round_d1224_task_t;

static void* blake2s_round_d1224_worker(void* raw) {
    blake2s_round_d1224_task_t* t = (blake2s_round_d1224_task_t*)raw;
    t->out = blake2s_round_d1224_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t blake2s_round_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    blake2s_round_d1224_task_t ta = {a, na, 0};
    blake2s_round_d1224_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, blake2s_round_d1224_worker, &ta);
    pthread_create(&th2, NULL, blake2s_round_d1224_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
