/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_agents.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	parse_agents(t_ctx *c, t_reader *r)
{
	int	i;

	i = 0;
	c->qsum = 0;
	while (i < c->n)
	{
		c->qsum += read_num(r);
		c->olen[i] = read_int(r);
		c->pin[i] = read_int(r);
		c->pout[i] = read_int(r);
		i++;
	}
}
