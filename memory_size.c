/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory_size.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gchinaul <gchinaul@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/16 16:17:32 by gchinaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

/* TINY from 1 to n bytes stored in N bytes big zones
 * SMALL from (n + 1) to m bytes stored in M bytes big zones
 * total size for new mmap zone with aligned pages size
 */
size_t	get_zone_total_size(t_zone_type type, size_t units)
{
	size_t	pagesize;
	size_t	target;
	size_t	needed;

	pagesize = (size_t)getpagesize();
	if (type == TINY)
	{
		target = 1000 * (128 + sizeof(t_header)) + sizeof(t_zone);
	}
	else if (type == SMALL)
	{
		target = 100 * (1024 + sizeof(t_header)) + sizeof(t_zone);
	}
	else
		target = units + sizeof(t_header) + sizeof(t_zone) + sizeof(t_header);
	if (type != LARGE)
	{
		needed = units * sizeof(t_header) + sizeof(t_zone);
		if (needed > target)
			target = needed;
	}
	return (((target + pagesize - 1) / pagesize) * pagesize);
}

/* New memory zone added with the os system -> mmap
 * Init arena and first free memory bloc (or memory bloc LARGE)
 */
static void	init_zone(t_zone *zone, t_header *up, t_zone_type type,
		size_t nupsize)
{
	zone->type = type;
	zone->size = get_zone_total_size(type, nupsize);
	if (type == LARGE)
	{
		up->s.size = nupsize;
		up->s.free = 0;
		up->s.ptr = NULL;
		return ;
	}
	up->s.size = (zone->size - sizeof(t_zone)) / sizeof(t_header);
	up->s.free = 1;
	up->s.ptr = up;
	zone->base.s.ptr = up;
	zone->freep = up;
	zone->base.s.size = 0;
	zone->base.s.free = 0;
}

t_header	*morecore(t_zone_type type, size_t nupsize)
{
	size_t		zone_size;
	void		*addr;
	t_zone		*zone;
	t_header	*up;

	zone_size = get_zone_total_size(type, nupsize);
	addr = mmap(NULL, zone_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE,
			-1, 0);
	if (addr == MAP_FAILED)
		return (NULL);
	zone = (t_zone *)addr;
	up = (t_header *)((char *)zone + sizeof(t_zone));
	zone->next = g_zones;
	g_zones = zone;
	init_zone(zone, up, type, nupsize);
	return (up);
}
