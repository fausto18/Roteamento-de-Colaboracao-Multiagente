/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_one.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	fill_one(t_ctx *c, int x, int dir, int *dst)
{
	t_top	t;
	int		j;

	t.cnt = 0;
	j = 0;
	while (j < c->n)
	{
		if (j != x)
			insert_top(&t, c->knb, edge_val(c, x, j, dir), j);
		j++;
	}
	j = 0;
	while (j < c->knb)
	{
		dst[j] = t.id[j];
		j++;
	}
}
