/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: havu <havu@student.42prague.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:51:07 by havu              #+#    #+#             */
/*   Updated: 2026/11/25 15:51:38 by havu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static bool	sort_small(t_stack_node **a, t_stack_node **b, t_bench *bench);
static void	sort_by_disorder(t_stack_node **a, t_stack_node **b,
				t_bench *bench, double dis);
void		adaptive(t_stack_node **a, t_stack_node **b, t_bench *bench);

static bool	sort_small(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	int	len;

	len = stack_len(*a);
	if (len == 2)
	{
		if ((*a)->value > (*a)->next->value)
			sa(a, 0, bench);
		return (true);
	}
	if (len >= 3 && len <= 5)
	{
		if (!is_sorted(*a))
			handle_five(a, b, bench);
		return (true);
	}
	return (false);
}

static void	sort_by_disorder(t_stack_node **a, t_stack_node **b,
		t_bench *bench, double dis)
{
	if (dis < 0.2)
		simple(a, b, bench);
	else if (dis < 0.5)
		medium(a, b, bench);
	else
		complex(a, b, bench);
}

void	adaptive(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	double	dis;

	if (sort_small(a, b, bench))
		return ;
	if (bench)
		dis = bench->disorder;
	else
		dis = compute_disorder(*a);
	sort_by_disorder(a, b, bench, dis);
}
