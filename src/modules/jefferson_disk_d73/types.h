#ifndef JEFFERSON_DISK_D73_TYPES_H
#define JEFFERSON_DISK_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define JEFFERSON_DISK_D73_MAX_TEXT 128U
#define JEFFERSON_DISK_D73_MAX_KEY 32U
#define JEFFERSON_DISK_D73_MAX_DISKS 8U
typedef struct {
    uint8_t base[26];
    size_t ndisks;
    size_t offset;
    uint8_t ready;
} jefferson_disk_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} jefferson_disk_d73_meta_t;

#endif /* JEFFERSON_DISK_D73_TYPES_H */
