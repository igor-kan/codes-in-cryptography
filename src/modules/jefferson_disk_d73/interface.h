#ifndef JEFFERSON_DISK_D73_INTERFACE_H
#define JEFFERSON_DISK_D73_INTERFACE_H

#include "types.h"
#include "errors.h"

jefferson_disk_d73_err_t jefferson_disk_d73_init(jefferson_disk_d73_t* cipher, const char* key, size_t klen, size_t ndisks, size_t offset);
jefferson_disk_d73_err_t jefferson_disk_d73_encrypt(const jefferson_disk_d73_t* cipher, const char* in, size_t len, char* out);
jefferson_disk_d73_err_t jefferson_disk_d73_decrypt(const jefferson_disk_d73_t* cipher, const char* in, size_t len, char* out);

jefferson_disk_d73_err_t jefferson_disk_d73_validate_len(size_t n);
uint64_t jefferson_disk_d73_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t jefferson_disk_d73_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
jefferson_disk_d73_err_t jefferson_disk_d73_verify_guard(bool cond);

#endif /* JEFFERSON_DISK_D73_INTERFACE_H */
