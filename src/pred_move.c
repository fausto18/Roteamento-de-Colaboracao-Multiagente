/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pred_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	pred_move(t_ctx *c, t_move *m)
{
	int	y;

	m->a = (int)(rng_next(c) % (t_ull)c->n);
	m->len = short_len(c);
	if (rng_next(c) % 2 == 0)
		m->len = run_fwd(c, m->a);
	if (m->a + m->len > c->n)
		return (0);
	y = pick_nb(c, c->nb_pred, c->ord[m->a]);
	m->b = target_after(m->a, m->len, c->pos[y]);
	return (m->b >= 0 && m->b != m->a);
}
