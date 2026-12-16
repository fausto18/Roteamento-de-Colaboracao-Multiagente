/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alloc_adj.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	alloc_adj(t_adj **a, int n)
{
	int	i;

	*a = (t_adj *)calloc(n, sizeof(t_adj));
	if (!*a)
		return (1);
	i = 0;
	while (i < n)
	{
		(*a)[i].v = (int *)malloc(sizeof(int) * n);
		if (!(*a)[i].v)
			return (1);
		i++;
	}
	return (0);
}
