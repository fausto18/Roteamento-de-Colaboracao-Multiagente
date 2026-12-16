/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alloc_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	alloc_int(t_ctx *c)
{
	c->lo = (int *)malloc(sizeof(int) * c->n);
	c->hi = (int *)malloc(sizeof(int) * c->n);
	c->ord = (int *)malloc(sizeof(int) * c->n);
	c->pos = (int *)malloc(sizeof(int) * c->n);
	c->topo = (int *)malloc(sizeof(int) * c->n);
	c->deg = (int *)malloc(sizeof(int) * c->n);
	c->best_ord = (int *)malloc(sizeof(int) * c->n);
	c->pen_ord = (int *)malloc(sizeof(int) * c->n);
	c->tmp = (int *)malloc(sizeof(int) * c->n);
	c->nb_succ = (int *)malloc(sizeof(int) * c->n * K_NB);
	c->nb_pred = (int *)malloc(sizeof(int) * c->n * K_NB);
	return (!c->lo || !c->hi || !c->ord || !c->pos || !c->topo
		|| !c->deg || !c->best_ord || !c->pen_ord || !c->tmp
		|| !c->nb_succ || !c->nb_pred);
}
