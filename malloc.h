#ifndef MALLOC_H
#define MALLOC_H

#define _GNU_SOURCE
#include <unistd.h>
#include <sys/mman.h>
#include <pthread.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#ifndef MAP_ANON
# define MAP_ANON MAP_ANONYMOUS
#endif

typedef long Align;

union header {
    struct {
        union header *ptr;
        size_t size;
        int free;
    } s;
    Align x;
};

typedef union header Header;

typedef enum e_zone_type {
    TINY,
    SMALL,
    LARGE
} t_zone_type;

typedef struct s_zone {

    t_zone_type type;
    size_t size;
    struct s_zone *next;
    Header base;
    Header *freep;
} t_zone;

extern t_zone *g_zones;
extern pthread_mutex_t g_mutex;

void *malloc(size_t nbytes);
void free(void *ap);

size_t get_zone_total_size(t_zone_type type, size_t units);
Header *morecore(t_zone_type type, size_t nupsize);

void *realloc(void *ptr, size_t size);
void *reallocf(void *ptr, size_t size);
void *calloc(size_t nmemb, size_t size);

void show_alloc_mem();
void show_alloc_mem_ex();

#endif
