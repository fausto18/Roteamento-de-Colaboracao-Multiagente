/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_matrix.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	parse_matrix(t_ctx *c, int which, t_reader *r)
{
	size_t	i;
	size_t	count;

	count = (size_t)c->n * (size_t)c->n;
	i = 0;
	while (i < count)
	{
		c->w[2 * i + which] = (int)llround(read_num(r) * 1000.0);
		i++;
	}
}
