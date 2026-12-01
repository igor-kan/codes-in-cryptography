#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} simeck64_block_d64_task_t;

static void* simeck64_block_d64_worker(void* raw) {
    simeck64_block_d64_task_t* t = (simeck64_block_d64_task_t*)raw;
    t->out = simeck64_block_d64_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t simeck64_block_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    simeck64_block_d64_task_t ta = {a, na, 0};
    simeck64_block_d64_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, simeck64_block_d64_worker, &ta);
    pthread_create(&th2, NULL, simeck64_block_d64_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
