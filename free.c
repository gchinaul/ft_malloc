/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gchinaul <gchinaul@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/16 16:17:32 by gchinaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

static t_zone	*find_target_zone(void *ptr)
{
	t_zone	*zone;

	zone = g_zones;
	while (zone)
	{
		if (ptr > (void *)zone && ptr < (void *)((char *)zone + zone->size))
			return (zone);
		zone = zone->next;
	}
	return (NULL);
}

static void	unlink_large_zone(t_zone *target)
{
	t_zone	*zone;

	if (g_zones == target)
		g_zones = target->next;
	else
	{
		zone = g_zones;
		while (zone && zone->next != target)
			zone = zone->next;
		if (zone)
			zone->next = target->next;
	}
	munmap(target, target->size);
}

static void	merge_free_block(t_zone *zone, t_header *block)
{
	t_header	*prev;

	prev = zone->freep;
	while (!(block > prev && block < prev->s.ptr))
	{
		if (prev >= prev->s.ptr && (block > prev || block < prev->s.ptr))
			break ;
		prev = prev->s.ptr;
	}
	if (block + block->s.size == prev->s.ptr)
	{
		block->s.size += prev->s.ptr->s.size;
		block->s.ptr = prev->s.ptr->s.ptr;
	}
	else
		block->s.ptr = prev->s.ptr;
	if (prev + prev->s.size == block)
	{
		prev->s.size += block->s.size;
		prev->s.ptr = block->s.ptr;
	}
	else
		prev->s.ptr = block;
	zone->freep = prev;
}

void	free(void *ptr)
{
	t_zone		*zone;
	t_header	*block;

	if (!ptr)
		return ;
	pthread_mutex_lock(&g_mutex);
	block = (t_header *)ptr - 1;
	zone = find_target_zone(ptr);
	if (!zone)
	{
		pthread_mutex_unlock(&g_mutex);
		return ;
	}
	if (zone->type == LARGE)
	{
		unlink_large_zone(zone);
		pthread_mutex_unlock(&g_mutex);
		return ;
	}
	block->s.free = 1;
	merge_free_block(zone, block);
	pthread_mutex_unlock(&g_mutex);
}
