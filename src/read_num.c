/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_num.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

double	read_num(t_reader *r)
{
	double	v;

	while (r->ch != EOF && !is_digit(r->ch))
		next_char(r);
	v = 0;
	while (is_digit(r->ch))
	{
		v = v * 10 + (r->ch - '0');
		next_char(r);
	}
	if (r->ch == '.' || r->ch == ',')
	{
		next_char(r);
		v += read_frac(r);
	}
	return (v);
}
