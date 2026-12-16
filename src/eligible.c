/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eligible.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	eligible(t_ctx *c, int i, int k, int pass)
{
	if (c->pos[i] >= 0)
		return (0);
	if (pass == 2)
		return (1);
	if (c->deg[i] != c->pre[i].n)
		return (0);
	if (pass == 0 && c->lo[i] > k)
		return (0);
	return (1);
}
