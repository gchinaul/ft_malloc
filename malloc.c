/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: g <g@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/20 16:36:45 by g                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

t_zone				*g_zones = NULL;
pthread_mutex_t		g_mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

static t_zone_type	get_zone_type(size_t nbytes)
{
	if (nbytes <= 992)
		return (TINY);
	if (nbytes <= 128 * 1024)
		return (SMALL);
	return (LARGE);
}

static void	*allocate_from_zone(t_zone *zone, size_t nunits)
{
	t_header	*p;
	t_header	*prevp;

	prevp = zone->freep;
	p = prevp->s.ptr;
	while (p != prevp)
	{
		if (p->s.free && p->s.size >= nunits)
			break ;
		prevp = p;
		p = p->s.ptr;
	}
	if (!(p->s.free && p->s.size >= nunits))
		return (NULL);
	if (p->s.size == nunits)
		prevp->s.ptr = p->s.ptr;
	else
	{
		p->s.size -= nunits;
		p += p->s.size;
		p->s.size = nunits;
	}
	p->s.free = 0;
	zone->freep = prevp;
	return (p + 1);
}

static void	*find_and_allocate(t_zone_type type, size_t nunits)
{
	t_zone	*zone;
	void	*result;

	zone = g_zones;
	while (zone)
	{
		if (zone->type == type)
		{
			result = allocate_from_zone(zone, nunits);
			if (result)
				return (result);
		}
		zone = zone->next;
	}
	return (NULL);
}

static void	*allocate_new_zone(t_zone_type type, size_t nunits)
{
	t_header	*up;

	up = morecore(type, nunits);
	if (!up)
		return (NULL);
	if (type != LARGE && up->s.size > nunits)
	{
		up->s.size -= nunits;
		up += up->s.size;
		up->s.size = nunits;
	}
	up->s.free = 0;
	return (up + 1);
}

void	*malloc(size_t nbytes)
{
	size_t		nunits;
	t_zone_type	type;
	void		*result;

	if (nbytes == 0 || (nbytes > SIZE_MAX - sizeof(t_header) + 1))
		return (NULL);
	nunits = (nbytes + sizeof(t_header) - 1) / sizeof(t_header) + 1;
	if (nunits > SIZE_MAX / sizeof(t_header))
		return (NULL);
	type = get_zone_type(nbytes);
	pthread_mutex_lock(&g_mutex);
	if (type != LARGE)
	{
		result = find_and_allocate(type, nunits);
		if (result)
		{
			pthread_mutex_unlock(&g_mutex);
			return (result);
		}
	}
	result = allocate_new_zone(type, nunits);
	pthread_mutex_unlock(&g_mutex);
	return (result);
}
