/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	random_move(t_ctx *c, t_move *m)
{
	int	d;

	m->a = (int)(rng_next(c) % (t_ull)c->n);
	d = rand_dist(c);
	m->b = m->a + d;
	if (rng_next(c) % 2 == 0)
		m->b = m->a - d;
	m->len = 1;
	m->kind = 1;
	if (rng_next(c) % 3 == 0)
		m->kind = 0;
	return (m->b >= 0 && m->b < c->n);
}
