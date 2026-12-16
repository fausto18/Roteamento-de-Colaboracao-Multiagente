/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rebuild_from.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	rebuild_from(t_ctx *c, int start)
{
	int	k;

	k = start;
	while (k < c->n)
	{
		c->tpre[k + 1] = c->tpre[k] + c->olen[c->ord[k]];
		c->pc[k + 1] = c->pc[k] + c->pin[c->ord[k]] * c->tpre[k];
		c->pg[k + 1] = c->pg[k];
		c->pe[k + 1] = c->pe[k];
		if (k + 1 < c->n)
		{
			c->pg[k + 1] += wgain(c, c->ord[k], c->ord[k + 1]);
			c->pe[k + 1] += wrisk(c, c->ord[k], c->ord[k + 1]);
		}
		k++;
	}
}
