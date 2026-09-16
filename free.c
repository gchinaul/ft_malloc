#include "malloc.h"

void
free(void *ap) {

    Header *bp, *p;

    if (!ap) {
        return ;
    }

    pthread_mutex_lock(&g_mutex);
    bp = (Header *)ap - 1;

    t_zone *zone = g_zones;
    t_zone *target_zone = NULL;

    while (zone) {

        if ((void *)ap > (void *)zone && (void *)ap < (void *)zone + zone->size) {
            target_zone = zone;
            break ;
        }
        zone = zone->next;
    }

    if (!target_zone) {
        pthread_mutex_unlock(&g_mutex);
        return ;
    }

    if (target_zone->type == LARGE) {
        if (g_zones == target_zone) {
            g_zones = target_zone->next;
        }

        else {

            t_zone *tmp = g_zones;
            while (tmp && tmp->next != target_zone) {
                tmp = tmp->next;
            }

            if (tmp) {
                tmp->next = target_zone->next;
            }
        }

        munmap(target_zone, target_zone->size);
        pthread_mutex_unlock(&g_mutex);
        return ;
    }

    bp->s.free = 1;
    for (p = target_zone->freep; !(bp > p && bp < p->s.ptr); p = p->s.ptr) {

        if (p >= p->s.ptr && (bp > p || bp < p->s.ptr)) {
            break;
        }
    }

    if (bp + bp->s.size == p->s.ptr) {
        bp->s.size += p->s.ptr->s.size;
        bp->s.ptr = p->s.ptr->s.ptr;
    }

    else {
        bp->s.ptr = p->s.ptr;
    }

    if (p + p->s.size == bp) {
        p->s.size += bp->s.size;
        p->s.ptr = bp->s.ptr;
    }

    else {
        p->s.ptr = bp;
    }

    target_zone->freep = p;
    pthread_mutex_unlock(&g_mutex);
}
