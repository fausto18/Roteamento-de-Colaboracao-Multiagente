/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_sums.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	new_sums(t_ctx *c, t_move *m, t_tot *s)
{
	t_ll	t;
	int		k;
	int		prev;
	int		x;
	int		lo;

	lo = move_lo(m);
	t = c->tpre[lo];
	prev = -1;
	if (lo > 0)
		prev = c->ord[lo - 1];
	zero_tot(s);
	k = lo;
	while (k <= move_hi(m))
	{
		x = mv_at(c, m, k);
		s->cost += c->pin[x] * t;
		t += c->olen[x];
		add_edge(c, s, prev, x);
		prev = x;
		k++;
	}
	if (k < c->n)
		add_edge(c, s, prev, c->ord[k]);
}
