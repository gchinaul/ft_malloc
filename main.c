/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gchinaul <gchinaul@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 16:17:32 by gchinaul          #+#    #+#             */
/*   Updated: 2026/09/16 16:17:32 by gchinaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void	test_allocations(char **tiny, char **small, char **large)
{
	int	*array;
	int	i;

	printf("1 Alloc (TINY, SMALL, LARGE)\n");
	*tiny = malloc(64);
	*small = malloc(4000);
	*large = malloc(200000);
	assert(*tiny && *small && *large);
	strcpy(*tiny, "Hello TINY");
	strcpy(*small, "Hello SMALL");
	strcpy(*large, "Hello LARGE");
	printf("tiny: %s | small: %s | large: %s\n", *tiny, *small, *large);
	show_alloc_mem();
	printf("\n2, CALLOC (INIT A ZERO)\n");
	array = calloc(50, sizeof(int));
	assert(array);
	i = 0;
	while (i < 50)
	{
		assert(array[i] == 0);
		i++;
	}
	show_alloc_mem();
	free(array);
}

static char	*test_realloc(char *tiny, char **rf)
{
	printf("\n3 REALLOC\n");
	tiny = realloc(tiny, 512);
	assert(tiny);
	strcpy(tiny, "Hello TINY -> realloc");
	printf("tiny realloc : %s\n", tiny);
	show_alloc_mem();
	printf("\n4 REALLOC\n");
	*rf = malloc(40);
	assert(*rf);
	*rf = realloc(*rf, 1024);
	assert(*rf);
	printf("reallocf success\n");
	return (tiny);
}

static void	test_free(void *tiny, void *small, void *large, void *rf)
{
	printf("\n5 FREE\n");
	free(small);
	free(rf);
	show_alloc_mem();
	printf("\n6 TOTAL FREE\n");
	free(tiny);
	free(large);
	show_alloc_mem();
}

static void	test_bonus(void)
{
	char	*p1;
	char	*p2;
	char	*p3;

	printf("\n7 Bonus\n");
	p1 = malloc(128);
	p2 = malloc(256);
	p3 = malloc(512);
	assert(p1 && p2 && p3);
	free(p2);
	show_alloc_mem_ex();
	free(p1);
	free(p3);
	printf("super tout marche\n");
}

int	main(void)
{
	char	*tiny;
	char	*small;
	char	*large;
	char	*rf;

	test_allocations(&tiny, &small, &large);
	rf = NULL;
	tiny = test_realloc(tiny, &rf);
	test_free(tiny, small, large, rf);
	test_bonus();
	return (0);
}
