/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_valid.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	find_valid(t_ctx *c, double *cur)
{
	c->mode = 1;
	*cur = objective(c, c->cost, c->gi, c->ei);
	open_window(c, *cur, PHASE1_SPAN);
	anneal_loop(c, cur);
	c->mode = 0;
	*cur = objective(c, c->cost, c->gi, c->ei);
	record(c, *cur);
}
