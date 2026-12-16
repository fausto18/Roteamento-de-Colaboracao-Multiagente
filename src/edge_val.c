/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edge_val.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

double	edge_val(t_ctx *c, int x, int j, int dir)
{
	int	a;
	int	b;

	a = x;
	b = j;
	if (dir == 1)
	{
		a = j;
		b = x;
	}
	return ((double)wgain(c, a, b) - c->lam * (double)wrisk(c, a, b));
}
