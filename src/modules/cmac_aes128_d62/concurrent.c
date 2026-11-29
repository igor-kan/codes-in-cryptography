#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} cmac_aes128_d62_task_t;

static void* cmac_aes128_d62_worker(void* raw) {
    cmac_aes128_d62_task_t* t = (cmac_aes128_d62_task_t*)raw;
    t->out = cmac_aes128_d62_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t cmac_aes128_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    cmac_aes128_d62_task_t ta = {a, na, 0};
    cmac_aes128_d62_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, cmac_aes128_d62_worker, &ta);
    pthread_create(&th2, NULL, cmac_aes128_d62_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
