/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_limits.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	parse_limits(t_ctx *c, t_reader *r)
{
	int	i;

	i = 0;
	while (i < c->n)
	{
		c->lo[i] = imax((int)read_int(r) - 1, 0);
		c->hi[i] = imin((int)read_int(r) - 1, c->n - 1);
		if (c->hi[i] < 0)
			c->hi[i] = c->n - 1;
		i++;
	}
}
