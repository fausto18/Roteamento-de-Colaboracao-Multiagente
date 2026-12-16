/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   old_sums.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	old_sums(t_ctx *c, t_move *m, t_tot *o)
{
	int	lo;
	int	hi;
	int	s;
	int	e;

	lo = move_lo(m);
	hi = move_hi(m);
	s = imax(lo - 1, 0);
	e = imin(hi, c->n - 2);
	o->cost = c->pc[hi + 1] - c->pc[lo];
	o->g = c->pg[e + 1] - c->pg[s];
	o->e = c->pe[e + 1] - c->pe[s];
}
