/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   target_before.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsacufun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 12:00:00 by fsacufun          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by fsacufun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "agents.h"

int	target_before(int a, int len, int pz)
{
	if (pz >= a && pz < a + len)
		return (-1);
	if (pz < a)
		return (pz);
	return (pz - len);
}
