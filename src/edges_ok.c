/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edges_ok.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	edges_ok(t_ctx *c, t_move *m, int x)
{
	int	k;
	int	np;

	np = mv_pos(m, c->pos[x]);
	k = 0;
	while (k < c->pre[x].n)
	{
		if (mv_pos(m, c->pos[c->pre[x].v[k]]) >= np)
			return (0);
		k++;
	}
	k = 0;
	while (k < c->suc[x].n)
	{
		if (mv_pos(m, c->pos[c->suc[x].v[k]]) <= np)
			return (0);
		k++;
	}
	return (1);
}
