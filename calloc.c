#include "malloc.h"

// Allocates memory for an array of elements and init it to zero
void
*calloc(size_t nmemb, size_t size) {

    size_t total_size;
    void *ptr;

    if (nmemb == 0 || size == 0) {
        return (NULL);
    }

    if (nmemb > SIZE_MAX / size) {
        return (NULL);
    }

    total_size = nmemb * size;
    ptr = malloc(total_size);

    if (ptr) {
        memset(ptr, 0, total_size);
    }

    return (ptr);
}
