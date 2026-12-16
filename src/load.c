/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	load(t_ctx *c)
{
	t_reader	r;

	r.ch = getchar();
	parse_header(c, &r);
	if (ctx_alloc(c))
		return (1);
	parse_agents(c, &r);
	parse_matrix(c, 0, &r);
	parse_matrix(c, 1, &r);
	parse_edges(c, &r);
	parse_limits(c, &r);
	return (0);
}
