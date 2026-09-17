/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gchinaul <gchinaul@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/16 16:17:32 by gchinaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MALLOC_H
# define MALLOC_H

# define _GNU_SOURCE
# include <assert.h>
# include <pthread.h>
# include <stdint.h>
# include <stdio.h>
# include <string.h>
# include <sys/mman.h>
# include <unistd.h>

# ifndef MAP_ANON
#  define MAP_ANON MAP_ANONYMOUS
# endif

typedef long			t_align;

typedef union u_header
{
	struct				s_header
	{
		union u_header	*ptr;
		size_t			size;
		int				free;
	} s;
	t_align				x;
  char          __pad[32];
}						t_header;

typedef enum e_zone_type
{
	TINY,
	SMALL,
	LARGE
}						t_zone_type;

typedef struct s_zone
{
	t_zone_type			type;
	size_t				size;
	struct s_zone		*next;
	t_header			base;
	t_header			*freep;
  char          __pad[16];
}						t_zone;

extern t_zone			*g_zones;
extern pthread_mutex_t	g_mutex;

void					*malloc(size_t nbytes);
void					free(void *ap);

size_t					get_zone_total_size(t_zone_type type, size_t units);
t_header				*morecore(t_zone_type type, size_t nupsize);

void					*realloc(void *ptr, size_t size);
void					*reallocf(void *ptr, size_t size);
void					*calloc(size_t nmemb, size_t size);

void					show_alloc_mem(void);
void					show_alloc_mem_ex(void);

#endif
