/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   try_move.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	try_move(t_ctx *c, t_move *m, double *cur)
{
	t_tot	now;
	double	nv;

	if (!feasible(c, m))
		return (0);
	eval_move(c, m, &now);
	nv = objective(c, now.cost, now.g, now.e);
	if (!metropolis(c, nv, *cur))
		return (0);
	apply_move(c, m);
	commit_totals(c, m, &now);
	*cur = nv;
	return (1);
}
