/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	main(void)
{
	t_ctx	c;

	memset(&c, 0, sizeof(c));
	c.rng = 712367;
	c.best_obj = -1e18;
	c.pen_obj = -1e18;
	if (load(&c))
	{
		ctx_free(&c);
		return (1);
	}
	build_neighbors(&c);
	topo_sort(&c);
	propagate_limits(&c);
	build_initial(&c);
	run_anneal(&c);
	print_order(&c);
	ctx_free(&c);
	return (0);
}
