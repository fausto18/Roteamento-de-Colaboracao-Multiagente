/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alloc_ll.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	alloc_ll(t_ctx *c)
{
	c->olen = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->pin = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->pout = (t_ll *)malloc(sizeof(t_ll) * c->n);
	c->tpre = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pc = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pg = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	c->pe = (t_ll *)malloc(sizeof(t_ll) * (c->n + 1));
	return (!c->olen || !c->pin || !c->pout || !c->tpre || !c->pc
		|| !c->pg || !c->pe);
}
