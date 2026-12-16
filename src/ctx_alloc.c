/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctx_alloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	ctx_alloc(t_ctx *c)
{
	size_t	sq;

	if (c->n < 1 || alloc_ll(c) || alloc_int(c))
		return (1);
	sq = (size_t)c->n * (size_t)c->n;
	c->w = (int *)malloc(sizeof(int) * 2 * sq);
	if (!c->w)
		return (1);
	return (alloc_adj(&c->pre, c->n) || alloc_adj(&c->suc, c->n));
}
