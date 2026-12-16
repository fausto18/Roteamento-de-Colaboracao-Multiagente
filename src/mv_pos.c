/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mv_pos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	mv_pos(t_move *m, int p)
{
	if (m->kind == 0)
	{
		if (p == m->a)
			return (m->b);
		if (p == m->b)
			return (m->a);
		return (p);
	}
	if (p >= m->a && p < m->a + m->len)
		return (p + m->b - m->a);
	if (m->b > m->a && p >= m->a + m->len && p < m->b + m->len)
		return (p - m->len);
	if (m->b < m->a && p >= m->b && p < m->a)
		return (p + m->len);
	return (p);
}
