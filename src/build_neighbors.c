/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_neighbors.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	build_neighbors(t_ctx *c)
{
	int	x;

	c->knb = imin(K_NB, c->n - 1);
	c->lam = 0.002 * (c->qsum + 50.0 * (c->n - 1));
	x = 0;
	while (c->knb > 0 && x < c->n)
	{
		fill_one(c, x, 0, c->nb_succ + x * K_NB);
		fill_one(c, x, 1, c->nb_pred + x * K_NB);
		x++;
	}
}
