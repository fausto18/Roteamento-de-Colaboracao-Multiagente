/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	eval_move(t_ctx *c, t_move *m, t_tot *now)
{
	t_tot	old;

	old_sums(c, m, &old);
	new_sums(c, m, now);
	now->cost += c->cost - old.cost;
	now->g += c->gi - old.g;
	now->e += c->ei - old.e;
}
