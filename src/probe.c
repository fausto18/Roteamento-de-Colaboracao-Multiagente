/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   probe.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

double	probe(t_ctx *c, t_move *m, double cur)
{
	t_tot	now;

	if (!feasible(c, m))
		return (0);
	eval_move(c, m, &now);
	if (c->mode == 0 && now.cost > c->budget)
		return (0);
	return (fabs(objective(c, now.cost, now.g, now.e) - cur));
}
