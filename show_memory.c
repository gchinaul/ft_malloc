#include "malloc.h"

// Actual status of memory. see all zones, blocs with addr, have total
void show_alloc_mem() {

    pthread_mutex_lock(&g_mutex);
    t_zone *zone = g_zones;
    size_t total = 0;

    while (zone) {

        if (zone->type == TINY) {
            printf("TINY : %p\n", (void *)zone);
        }
        else if (zone->type == SMALL) {
            printf("SMALL : %p\n", (void *)zone);
        }
        else if (zone->type == LARGE) {
            printf("LARGE : %p\n", (void *)zone);
        }

        if (zone->type == LARGE) {
            
            Header *h = (Header *)((char *)zone + sizeof(t_zone));
            size_t sz = (h->s.size - 1) * sizeof(Header);
            
            printf("%p - %p : %zu bytes\n", (void *)(h + 1), (void *)((char *)(h + 1) + sz), sz);
            total += sz;
        }

        else {
            Header *current = (Header *)((char *)zone + sizeof(t_zone));

            while ((void *)current < (void *)zone + zone->size) {
                
                if (current->s.size == 0) {
                    break;
                }
                if (!current->s.free) {
                    size_t sz = (current->s.size - 1) * sizeof(Header);
                    
                    printf("%p - %p : %zu bytes\n", (void *)(current + 1), (void *)((char *)(current + 1) + sz), sz);
                    total += sz;
                }

                current += current->s.size;
            }
        }

        zone = zone->next;
    }

    printf("total : %zu bytes\n", total);
    pthread_mutex_unlock(&g_mutex);
}

// Displays an extended detailed map of the allocated and free mmeory zones
void
show_alloc_mem_ex() {
 
    pthread_mutex_lock(&g_mutex);
 
    t_zone *zone = g_zones;
    size_t total_used = 0;
    size_t total_free = 0;
 
    while (zone) {
 
        if (zone->type == TINY)
            printf("TINY : %p\n", (void *)zone);
        else if (zone->type == SMALL)
            printf("SMALL : %p\n", (void *)zone);
        else if (zone->type == LARGE)
            printf("LARGE : %p\n", (void *)zone);
 
        if (zone->type == LARGE) {
 
            Header *h = (Header *)((char *)zone + sizeof(t_zone));
            size_t sz = (h->s.size - 1) * sizeof(Header);
 
            printf("%p - %p : %zu bytes\n", (void *)(h + 1), (void *)((char *)(h + 1) + sz), sz);
            total_used += sz;
        }
 
        else {
            Header *current = (Header *)((char *)zone + sizeof(t_zone));
 
            while ((void *)current < (void *)zone + zone->size) {
 
                if (current->s.size == 0)
                    break;
 
                size_t sz = (current->s.size - 1) * sizeof(Header);
 
                if (!current->s.free) {
                    printf("%p - %p : %zu bytes\n", (void *)(current + 1), (void *)((char *)(current + 1) + sz), sz);
                    total_used += sz;
                } else {
                    printf("  [FREE] %p - %p : %zu bytes\n", (void *)(current + 1), (void *)((char *)(current + 1) + sz), sz);
                    total_free += sz;
                }
 
                current += current->s.size;
            }
        }
 
        zone = zone->next;
    }
 
    printf("Total : %zu bytes\n", total_used);
    printf("Total free space : %zu bytes\n", total_free);
 
    pthread_mutex_unlock(&g_mutex);
}
