#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} rsa_crt_modexp_d1223_task_t;

static void* rsa_crt_modexp_d1223_worker(void* raw) {
    rsa_crt_modexp_d1223_task_t* t = (rsa_crt_modexp_d1223_task_t*)raw;
    t->out = rsa_crt_modexp_d1223_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t rsa_crt_modexp_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    rsa_crt_modexp_d1223_task_t ta = {a, na, 0};
    rsa_crt_modexp_d1223_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, rsa_crt_modexp_d1223_worker, &ta);
    pthread_create(&th2, NULL, rsa_crt_modexp_d1223_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
