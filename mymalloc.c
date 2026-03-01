#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "mymalloc.h"

#define MEMLENGTH 4096
static union {
    char bytes[MEMLENGTH];
    double not_used;
} heap;

static int initialized = 0;

typedef struct {
    size_t size;      // total chunk size INCLUDING header
    unsigned char allocated; // 0 free, 1 allocated
    unsigned char padding[7]; // pad header to 16 bytes total 
} header_t;

static size_t align8(size_t x) {
    return (x + 7) & ~((size_t)7);
}
static void leak_check(void);
static void init_heap(void) {
    if (initialized) return;
    initialized = 1;

    header_t *h = (header_t *)heap.bytes;
    h->size = MEMLENGTH;
    h->allocated = 0;

    atexit(leak_check);
}
void *mymalloc(size_t size, char *file, int line) {
    init_heap();
    if (size == 0) return NULL;

    size_t payload = align8(size);
    size_t needed = sizeof(header_t) + payload;

    if (needed > MEMLENGTH) {
        fprintf(stderr, "malloc: Requested size too large (%s:%d)\n", file, line);
        return NULL;
    }

    unsigned char *start = (unsigned char *)heap.bytes;
    unsigned char *end   = start + MEMLENGTH;

    header_t *cur = (header_t *)start;

    while ((unsigned char *)cur < end) {
        // sanity checks: detect corrupted headers
        if (cur->size < sizeof(header_t) ||
            (cur->size % 8) != 0 ||
            (unsigned char *)cur + cur->size > end) {
            fprintf(stderr, "Heap corruption detected (%s:%d)\n", file, line);
            exit(2);
        }
        if (!cur->allocated && cur->size >= needed) {
            size_t leftover = cur->size - needed;

            // split only if leftover can form a valid chunk
            if (leftover >= sizeof(header_t) + 8) {
                header_t *next = (header_t *)((unsigned char *)cur + needed);
                next->size = leftover;
                next->allocated = 0;
                cur->size = needed;
            }

            cur->allocated = 1;
            return (unsigned char *)cur + sizeof(header_t);
        }

       
        cur = (header_t *)((unsigned char *)cur + cur->size);

    }

    fprintf(stderr, "malloc: Unable to allocate %zu bytes (%s:%d)\n", size, file, line);
    return NULL;
}
void myfree(void *ptr, char *file, int line) {
    init_heap();

    if (ptr == NULL) return; 

    unsigned char *start = (unsigned char *)heap.bytes;
    unsigned char *end   = start + MEMLENGTH;

    unsigned char *p = (unsigned char *)ptr;


    if (p < start || p >= end) {
        fprintf(stderr, "free: Inappropriate pointer (outside heap) (%s:%d)\n", file, line);
        exit(2);
    }

    header_t *cur = (header_t *)start;
    header_t *prev = NULL;

    while ((unsigned char *)cur < end) {
        if (cur->size < sizeof(header_t) ||
            (cur->size % 8) != 0 ||
            (unsigned char *)cur + cur->size > end) {
            fprintf(stderr, "Heap corruption detected (%s:%d)\n", file, line);
            exit(2);
        }
        unsigned char *payload = (unsigned char *)cur + sizeof(header_t);


        if (payload == p) {
            if (cur->allocated == 0) {
                fprintf(stderr, "free: Inappropriate pointer (double free) (%s:%d)\n", file, line);
                exit(2);
            }

          
            cur->allocated = 0;

            // coalesce with next if free
            header_t *next = (header_t *)((unsigned char *)cur + cur->size);
            while((unsigned char *)next < end && next->allocated == 0 && next->size >= sizeof(header_t) && (next->size % 8) == 0 && (unsigned char *)next + next->size <= end) {
                cur->size += next->size;
                next = (header_t *)((unsigned char *)cur + cur->size);
            }

            // coalesce with prev if free
            if (prev != NULL && prev->allocated == 0) {
                prev->size += cur->size;
                header_t *n2 = (header_t *)((unsigned char *)prev + prev->size);
                while ((unsigned char *)n2 < end && n2->allocated == 0 && n2->size >= sizeof(header_t) && (n2->size % 8) == 0 && (unsigned char *)n2 + n2->size <= end) {
                    prev->size += n2->size;
                    n2 = (header_t *)((unsigned char *)prev + prev->size);
                }
            }

            return;
        }

        // move forward
        prev = cur;
        cur = (header_t *)((unsigned char *)cur + cur->size);
    }

    fprintf(stderr, "free: Inappropriate pointer (not in current heap) (%s:%d)\n", file, line);
    exit(2);
}
static void leak_check(void) {
    unsigned char *start = (unsigned char *)heap.bytes;
    unsigned char *end   = start + MEMLENGTH;

    size_t leaked_bytes = 0, leaked_objs = 0;

    header_t *cur = (header_t *)start;
    while ((unsigned char *)cur < end) {
        if (cur->size < sizeof(header_t) ||
            (cur->size % 8) != 0 ||
            (unsigned char *)cur + cur->size > end) {
            break;
        }

        if (cur->allocated) {
            leaked_objs++;
            leaked_bytes += (cur->size - sizeof(header_t));
        }

        cur = (header_t *)((unsigned char *)cur + cur->size);
    }

    if (leaked_objs > 0) {
        fprintf(stderr, "mymalloc: %zu bytes leaked in %zu objects.\n",
                leaked_bytes, leaked_objs);
    }
}