/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_anneal.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	run_anneal(t_ctx *c)
{
	double	cur;

	init_totals(c);
	c->mode = 0;
	cur = objective(c, c->cost, c->gi, c->ei);
	record(c, cur);
	if (c->cost > c->budget)
		find_valid(c, &cur);
	open_window(c, cur, 1e9);
	anneal_loop(c, &cur);
}
