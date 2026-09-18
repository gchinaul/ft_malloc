/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   realloc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: g <g@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/18 20:55:11 by g                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

/*
 * Read current block size under lock
 */
static size_t	get_old_size(t_header *bp)
{
	size_t	old_size;

	pthread_mutex_lock(&g_mutex);
	old_size = (bp->s.size - 1) * sizeof(t_header);
	pthread_mutex_unlock(&g_mutex);
	return (old_size);
}

/*
 * Reallocate a memory block while preserving its existing contents.
 */
void	*realloc(void *ptr, size_t size)
{
	t_header	*bp;
	size_t		old_size;
	void		*new_ptr;

	if (!ptr)
		return (malloc(size));
	if (size == 0)
	{
		free(ptr);
		return (NULL);
	}
	bp = (t_header *)ptr - 1;
	old_size = get_old_size(bp);
	if (old_size >= size)
		return (ptr);
	new_ptr = malloc(size);
	if (!new_ptr)
		return (NULL);
	memcpy(new_ptr, ptr, old_size);
	free(ptr);
	return (new_ptr);
}

/*
 * Reallocate a block and free the original block if allocation fails.
 */
void	*reallocf(void *ptr, size_t size)
{
	void	*new_ptr;

	new_ptr = realloc(ptr, size);
	if (!new_ptr && size != 0 && ptr != NULL)
	{
		free(ptr);
	}
	return (new_ptr);
}
