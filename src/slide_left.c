/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   slide_left.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	slide_left(t_ctx *c, int from, int to, int len)
{
	int	k;

	k = from;
	while (k < to)
	{
		c->ord[k] = c->ord[k + len];
		c->pos[c->ord[k]] = k;
		k++;
	}
}
