/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   better.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	better(t_ctx *c, int i, int best)
{
	if (best < 0 || c->hi[i] < c->hi[best])
		return (1);
	if (c->hi[i] != c->hi[best])
		return (0);
	return (c->olen[i] * c->pin[best] < c->olen[best] * c->pin[i]);
}
