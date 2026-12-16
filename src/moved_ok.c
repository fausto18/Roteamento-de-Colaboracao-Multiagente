/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moved_ok.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	moved_ok(t_ctx *c, t_move *m)
{
	int	k;

	if (m->kind == 0)
		return (edges_ok(c, m, c->ord[m->a])
			&& edges_ok(c, m, c->ord[m->b]));
	k = 0;
	while (k < m->len)
	{
		if (!edges_ok(c, m, c->ord[m->a + k]))
			return (0);
		k++;
	}
	return (1);
}
