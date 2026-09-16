#include "malloc.h"

// Reallocates a memory block  to a new size
void
*realloc(void *ptr, size_t size) {

    if (!ptr) {
        return malloc(size);
    }

    if (size == 0) {
        free(ptr);
        return (NULL);
    }

    Header *bp = (Header *)ptr - 1;
    size_t old_size = (bp->s.size - 1) * sizeof(Header);

    if (old_size >= size) {
        return (ptr);
    }

    void *new_ptr = malloc(size);
    if (!new_ptr) {
        return (NULL);
    }

    memcpy(new_ptr, ptr, old_size);
    free(ptr);

    return (new_ptr);
}

// Reallocates a memory, automatically freeing the old pointer on failure
void
*reallocf(void *ptr, size_t size) {

    void *new_ptr = realloc(ptr, size);

    if (!new_ptr && size != 0 && ptr != NULL) {
        free(ptr);
    }

    return (new_ptr);
}
