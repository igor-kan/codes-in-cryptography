#include "interface.h"
#include <pthread.h>

typedef struct {
    const uint64_t* ptr;
    size_t len;
    uint64_t out;
} idea_block_d66_task_t;

static void* idea_block_d66_worker(void* raw) {
    idea_block_d66_task_t* t = (idea_block_d66_task_t*)raw;
    t->out = idea_block_d66_fast_fold_u64(t->ptr, t->len);
    return NULL;
}

uint64_t idea_block_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb) {
    idea_block_d66_task_t ta = {a, na, 0};
    idea_block_d66_task_t tb = {b, nb, 0};
    pthread_t th1, th2;
    pthread_create(&th1, NULL, idea_block_d66_worker, &ta);
    pthread_create(&th2, NULL, idea_block_d66_worker, &tb);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    return ta.out ^ tb.out;
}
