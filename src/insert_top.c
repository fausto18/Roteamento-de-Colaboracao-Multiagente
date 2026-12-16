/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insert_top.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

void	insert_top(t_top *t, int cap, double v, int id)
{
	int	k;

	if (t->cnt == cap && v <= t->val[cap - 1])
		return ;
	k = t->cnt;
	if (k == cap)
		k--;
	else
		t->cnt++;
	while (k > 0 && t->val[k - 1] < v)
	{
		t->val[k] = t->val[k - 1];
		t->id[k] = t->id[k - 1];
		k--;
	}
	t->val[k] = v;
	t->id[k] = id;
}
