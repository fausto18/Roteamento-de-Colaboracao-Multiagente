/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calibrate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	calibrate(t_ctx *c, double cur)
{
	t_move	m;
	double	sum;
	double	d;
	int		cnt;
	int		i;

	sum = 0;
	cnt = 0;
	i = 0;
	while (c->n >= 2 && i < CALIB_ITERS)
	{
		if (random_move(c, &m))
		{
			d = probe(c, &m, cur);
			sum += d;
			if (d > 0)
				cnt++;
		}
		i++;
	}
	d = 1e-3;
	if (cnt > 0)
		d = sum / cnt;
	c->t0 = d * K_HOT;
	c->t1 = d * K_COLD;
}
