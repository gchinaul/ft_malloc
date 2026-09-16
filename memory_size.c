#include "malloc.h"

// TINY from 1 to n bytes stored in N bytes big zones
// SMALL from (n + 1) to m bytes stored in M bytes big zones
// total size for new mmap zone with aligned pages size
size_t
get_zone_total_size(t_zone_type type, size_t units) {

    size_t pagesize = (size_t)getpagesize();
    size_t target;
    size_t needed;

    if (type == TINY) {
        target = 1000 * (128 + sizeof(Header)) + sizeof(t_zone);
    }

    else if (type == SMALL) {
        target = 100 * (1024 + sizeof(Header)) + sizeof(t_zone);
    }

    else {
        target = units + sizeof(Header) + sizeof(t_zone) + sizeof(Header);
    }

    if (type != LARGE) {

        needed = units * sizeof(Header) + sizeof(t_zone);
        if (needed > target) {
            target = needed;
        }
    }

    return ((target + pagesize - 1) / pagesize) * pagesize;
}

// New memory zone added with the os system -> mmap
// Init arena and first free memory bloc (or memory bloc LARGE)
Header
*morecore(t_zone_type type, size_t nupsize) {

    size_t zone_size = get_zone_total_size(type, nupsize);
    void *addr = mmap(NULL, zone_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

    if (addr == MAP_FAILED) {
        return (NULL);
    }

    t_zone *zone = (t_zone *)addr;
    zone->type = type;
    zone->size = zone_size;
    zone->next = g_zones;
    g_zones = zone;

    Header *up = (Header *)((char *)zone + sizeof(t_zone));

    if (type == LARGE) {

        up->s.size = nupsize;
        up->s.free = 0;
        up->s.ptr = NULL;

        return (up);
    }

    up->s.size = (zone_size - sizeof(t_zone)) / sizeof(Header);
    up->s.free = 1;
    up->s.ptr = up;

    zone->base.s.ptr = zone->freep = up;
    zone->base.s.size = 0;
    zone->base.s.free = 0;

    return (up);
}
