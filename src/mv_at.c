/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mv_at.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	mv_at(t_ctx *c, t_move *m, int k)
{
	if (m->kind == 0)
	{
		if (k == m->a)
			return (c->ord[m->b]);
		if (k == m->b)
			return (c->ord[m->a]);
		return (c->ord[k]);
	}
	if (k >= m->b && k < m->b + m->len)
		return (c->ord[m->a + k - m->b]);
	if (m->b > m->a)
		return (c->ord[k + m->len]);
	return (c->ord[k - m->len]);
}
