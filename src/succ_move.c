/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   succ_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	succ_move(t_ctx *c, t_move *m)
{
	int	t;
	int	z;

	t = (int)(rng_next(c) % (t_ull)c->n);
	m->len = short_len(c);
	if (rng_next(c) % 2 == 0)
		m->len = run_bwd(c, c->pos[t]);
	m->a = c->pos[t] - m->len + 1;
	if (m->a < 0)
		return (0);
	z = pick_nb(c, c->nb_succ, t);
	m->b = target_before(m->a, m->len, c->pos[z]);
	return (m->b >= 0 && m->b != m->a);
}
