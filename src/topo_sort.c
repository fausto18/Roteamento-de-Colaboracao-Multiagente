/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   topo_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	topo_sort(t_ctx *c)
{
	int	i;
	int	h;

	i = 0;
	c->topo_n = 0;
	while (i < c->n)
	{
		c->deg[i] = c->pre[i].n;
		if (c->deg[i] == 0)
			push_topo(c, i);
		i++;
	}
	h = 0;
	while (h < c->topo_n)
	{
		release(c, c->topo[h]);
		h++;
	}
}
