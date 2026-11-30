#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} isaac_csprng_d63_task_t;

static void* isaac_csprng_d63_worker(void* raw) {
    isaac_csprng_d63_task_t* t = (isaac_csprng_d63_task_t*)raw;
    t->out = isaac_csprng_d63_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t isaac_csprng_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    isaac_csprng_d63_task_t ta = {a, na, 0};
    isaac_csprng_d63_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, isaac_csprng_d63_worker, &ta);
    pthread_create(&th2, NULL, isaac_csprng_d63_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
