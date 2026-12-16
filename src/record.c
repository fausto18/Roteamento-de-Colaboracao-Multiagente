/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   record.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	record(t_ctx *c, double cur)
{
	if (c->cost <= c->budget && (!c->has_valid || cur > c->best_obj))
	{
		c->best_obj = cur;
		c->has_valid = 1;
		copy_order(c, c->best_ord);
	}
	if (!c->has_valid && cur > c->pen_obj)
	{
		c->pen_obj = cur;
		copy_order(c, c->pen_ord);
	}
}
