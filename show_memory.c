/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   show_memory.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gchinaul <gchinaul@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/16 16:17:32 by gchinaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

static void	print_zone_header(t_zone *zone)
{
	if (zone->type == TINY)
		printf("TINY : %p\n", (void *)zone);
	else if (zone->type == SMALL)
		printf("SMALL : %p\n", (void *)zone);
	else
		printf("LARGE : %p\n", (void *)zone);
}

static void	print_large_block(t_zone *zone, size_t *used)
{
	t_header	*block;
	size_t		size;

	block = (t_header *)((char *)zone + sizeof(t_zone));
	size = (block->s.size - 1) * sizeof(t_header);
	printf("%p - %p : %zu bytes\n", (void *)(block + 1), (void *)((char *)(block
				+ 1) + size), size);
	*used += size;
}

static void	print_regular_blocks(t_zone *zone, size_t *used, size_t *free_space,
		int extended)
{
	t_header	*current;
	size_t		size;

	current = (t_header *)((char *)zone + sizeof(t_zone));
	while ((void *)current < (void *)zone + zone->size)
	{
		if (current->s.size == 0)
			break ;
		size = (current->s.size - 1) * sizeof(t_header);
		if (!current->s.free)
		{
			printf("%p - %p : %zu bytes\n", (void *)(current + 1),
				(void *)((char *)(current + 1) + size), size);
			*used += size;
		}
		else if (extended)
		{
			printf("  [FREE] %p - %p : %zu bytes\n", (void *)(current + 1),
				(void *)((char *)(current + 1) + size), size);
			*free_space += size;
		}
		current += current->s.size;
	}
}

/*
 * Actual status of memory. see all zones, blocs with addr, have total
 */
void	show_alloc_mem(void)
{
	t_zone	*zone;
	size_t	total;
	size_t	free_space;

	pthread_mutex_lock(&g_mutex);
	zone = g_zones;
	total = 0;
	free_space = 0;
	while (zone)
	{
		print_zone_header(zone);
		if (zone->type == LARGE)
			print_large_block(zone, &total);
		else
			print_regular_blocks(zone, &total, &free_space, 0);
		zone = zone->next;
	}
	printf("total : %zu bytes\n", total);
	pthread_mutex_unlock(&g_mutex);
}

/*
 * Displays an extended detailed map of the allocated and free mmeory zones
 */
void	show_alloc_mem_ex(void)
{
	t_zone	*zone;
	size_t	total;
	size_t	free_space;

	pthread_mutex_lock(&g_mutex);
	zone = g_zones;
	total = 0;
	free_space = 0;
	while (zone)
	{
		print_zone_header(zone);
		if (zone->type == LARGE)
			print_large_block(zone, &total);
		else
			print_regular_blocks(zone, &total, &free_space, 1);
		zone = zone->next;
	}
	printf("Total : %zu bytes\n", total);
	printf("Total free space : %zu bytes\n", free_space);
	pthread_mutex_unlock(&g_mutex);
}
