/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commit_totals.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	commit_totals(t_ctx *c, t_move *m, t_tot *t)
{
	c->cost = t->cost;
	c->gi = t->g;
	c->ei = t->e;
	rebuild_from(c, imax(move_lo(m) - 1, 0));
}
