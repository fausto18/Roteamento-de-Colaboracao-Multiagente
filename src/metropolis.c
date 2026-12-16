/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metropolis.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	metropolis(t_ctx *c, double nv, double cur)
{
	double	r;

	if (nv >= cur)
		return (1);
	if (cur - nv > 40.0 * c->temp)
		return (0);
	r = (double)(rng_next(c) % 1000000) / 1e6;
	return (exp((nv - cur) / c->temp) > r);
}
