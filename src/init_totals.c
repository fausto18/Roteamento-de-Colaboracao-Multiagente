/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_totals.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	init_totals(t_ctx *c)
{
	int	k;

	c->cbase = 0;
	k = 0;
	while (k < c->n)
	{
		c->cbase += c->pout[k] * c->olen[k];
		k++;
	}
	c->tpre[0] = c->l0;
	c->pc[0] = 0;
	c->pg[0] = 0;
	c->pe[0] = 0;
	rebuild_from(c, 0);
	c->cost = c->cbase + c->pc[c->n];
	c->gi = c->pg[c->n];
	c->ei = c->pe[c->n];
}
