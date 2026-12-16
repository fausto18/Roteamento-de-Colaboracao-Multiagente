/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   anneal_loop.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	anneal_loop(t_ctx *c, double *cur)
{
	t_move	m;
	t_ll	it;

	it = 0;
	while (c->n >= 2)
	{
		if ((it & 255) == 0 && !update_temp(c))
			break ;
		it++;
		if (next_move(c, &m) && try_move(c, &m, cur) && c->mode == 0)
			record(c, *cur);
		if (c->mode == 1 && c->cost <= c->budget)
			break ;
	}
}
