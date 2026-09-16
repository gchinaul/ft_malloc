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



#endif
