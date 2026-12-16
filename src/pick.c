/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pick.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	pick(t_ctx *c, int k, int pass)
{
	int	i;
	int	best;

	i = 0;
	best = -1;
	while (i < c->n)
	{
		if (eligible(c, i, k, pass) && better(c, i, best))
			best = i;
		i++;
	}
	return (best);
}
