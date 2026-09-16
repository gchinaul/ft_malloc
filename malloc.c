#include "ft_malloc.h"

t_zone *g_zones = NULL;
pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;

void
*malloc(size_t nbytes) {

  Header       *p, *prevp;
  size_t       nunits;
  t_zone_type  type;

  if (nbytes == 0) {
    return (NULL);
  }

  pthread_mutex_lock(&g_mutex);
  nunits = (nbytes + sizeof(Header) -1) / sizeof(Header) + 1;

  // 1024 - 32 = 992 nbytes
  if (nbytes <= 992) {
    type = TINY;
  }

  // 128 * 1024 = 128 kbytes
  else if (nbytes <= 128 * 1024) {
    type = SMALL;
  }

  // > 128 kbytes use now mmap and memo sys
  else {
    type = LARGE;
  }

  if (type == LARGE) {
    
    Header *up = morecore(type, nunits);
    pthread_mutex_unlock(&g_mutex);

    if (!up) {
      return (NULL);
    }

    return (void *)(up + 1);
  }

  //search for free zone, used zone, no malloc zone
  t_zone *zone = g_zones;
  while (zone) {

    if (zone->type == type) {

      if ((prevp = zone->freep) == NULL) {
	zone->base.s.ptr = zone->freep = prevp = &zone->base;
	zone->base.s.size = 0;
      }

      for (p = prevp->s.ptr; ; prevp = p, p = p->s.ptr) {
	if (p->s.free && p->s.size >= nunits) {
	  if (p->s.size == nunits) {
	    prevp->s.ptr = p->s.ptr;
	  }

	  else {
	    p->s.size -= nunits;
	    p += p->s.size;
	    p->s.size = nunits;
	  }

	  p->s.free = 0;
	  zone->freep = prevp;
	  pthread_mutex_unlock(&g_mutex);

	  return (void *)(p + 1);
	}

	if (p == zone->freep) {
	  break;
	}
      }
    }
    zone = zone->next;
  }

  //search failed ? morecore have new memory zone sys
  Header *up = morecore(type, nunits);

  if (!up) {
    pthread_mutex_unlock(&g_mutex);
    return (NULL);
  }

  if (type != LARGE) {
    p = up;
    if (p->s.size > nunits) {
      p->s.size -= nunits;
      p += p->s.size;
      p->s.size = nunits;
    }

    p->s.free = 0;
    pthread_mutex_unlock(&g_mutex);

    return (void *)(p + 1);
  }

  pthread_mutex_unlock(&g_mutex);
  return (void *)(up + 1);
}
