/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctx_free.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	ctx_free(t_ctx *c)
{
	free(c->olen);
	free(c->pin);
	free(c->pout);
	free(c->tpre);
	free(c->w);
	free(c->pc);
	free(c->pg);
	free(c->pe);
	free(c->lo);
	free(c->hi);
	free(c->ord);
	free(c->pos);
	free(c->topo);
	free(c->deg);
	free(c->best_ord);
	free(c->pen_ord);
	free(c->tmp);
	free(c->nb_succ);
	free(c->nb_pred);
	free_adj(c->pre, c->n);
	free_adj(c->suc, c->n);
}
