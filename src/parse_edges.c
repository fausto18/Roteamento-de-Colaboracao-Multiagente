/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_edges.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	parse_edges(t_ctx *c, t_reader *r)
{
	int	i;
	int	u;
	int	v;

	c->m = (int)read_int(r);
	i = 0;
	while (i < c->m)
	{
		u = (int)read_int(r) - 1;
		v = (int)read_int(r) - 1;
		if (u >= 0 && v >= 0 && u < c->n && v < c->n)
		{
			adj_add(&c->suc[u], v);
			adj_add(&c->pre[v], u);
		}
		i++;
	}
}
