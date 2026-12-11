#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} affine_cipher_d69_task_t;

static void* affine_cipher_d69_worker(void* raw) {
    affine_cipher_d69_task_t* t = (affine_cipher_d69_task_t*)raw;
    t->out = affine_cipher_d69_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t affine_cipher_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    affine_cipher_d69_task_t ta = {a, na, 0};
    affine_cipher_d69_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, affine_cipher_d69_worker, &ta);
    pthread_create(&th2, NULL, affine_cipher_d69_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
