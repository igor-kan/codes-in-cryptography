#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} salsa20_core_d1224_task_t;

static void* salsa20_core_d1224_worker(void* raw) {
    salsa20_core_d1224_task_t* t = (salsa20_core_d1224_task_t*)raw;
    t->out = salsa20_core_d1224_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t salsa20_core_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    salsa20_core_d1224_task_t ta = {a, na, 0};
    salsa20_core_d1224_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, salsa20_core_d1224_worker, &ta);
    pthread_create(&th2, NULL, salsa20_core_d1224_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
