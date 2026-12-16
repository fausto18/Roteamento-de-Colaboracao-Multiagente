/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   propagate_limits.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	propagate_limits(t_ctx *c)
{
	int	h;

	h = 0;
	while (h < c->topo_n)
	{
		push_lo(c, c->topo[h]);
		h++;
	}
	h = c->topo_n - 1;
	while (h >= 0)
	{
		pull_hi(c, c->topo[h]);
		h--;
	}
}
