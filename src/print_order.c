/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_order.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	print_order(t_ctx *c)
{
	int	*out;
	int	k;

	out = c->pen_ord;
	if (c->has_valid)
		out = c->best_ord;
	k = 0;
	while (k < c->n)
	{
		printf("%d", out[k] + 1);
		if (k + 1 < c->n)
			printf(" ");
		else
			printf("\n");
		k++;
	}
}
