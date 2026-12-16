/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objective.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

double	objective(t_ctx *c, t_ll cost, t_ll g, t_ll e)
{
	double	excess;
	double	b;

	b = (double)c->budget;
	if (c->mode == 1)
		return (-(double)cost / b);
	excess = 0;
	if (cost > c->budget)
		excess = (double)(cost - c->budget) / b;
	return (log(c->qsum + (double)g / 1000.0 + 1e-9) - (double)cost / b
		- 0.002 * (double)e / 1000.0 - 60.0 * excess);
}
