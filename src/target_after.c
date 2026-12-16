/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   target_after.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	target_after(int a, int len, int py)
{
	if (py >= a && py < a + len)
		return (-1);
	if (py < a)
		return (py + 1);
	return (py - len + 1);
}
