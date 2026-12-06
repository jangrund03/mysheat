/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tiny_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: havu <havu@student.42prague.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:51:07 by havu              #+#    #+#             */
/*   Updated: 2026/11/25 15:51:38 by havu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void		complex(t_stack_node **a, t_stack_node **b, t_bench *bench);
static void	move_nodes(t_stack_node **a, t_stack_node **b, t_bench *bench);
static void	rotate_smallest_top(t_stack_node **a, t_bench *bench);
static void	rotate_both(t_stack_node **a, t_stack_node **b,
				t_stack_node *cheapest_node, t_bench *bench);
static void	rev_rotate_both(t_stack_node **a, t_stack_node **b,
				t_stack_node *cheapest_node, t_bench *bench);

static void	rotate_both(t_stack_node **a, t_stack_node **b,
						t_stack_node *cheapest_node, t_bench *bench)
{
	while (*a != cheapest_node->target_node && *b != cheapest_node)
		rr(a, b, bench);
	set_current_position(*a);
	set_current_position(*b);
}

static void	rev_rotate_both(t_stack_node **a, t_stack_node **b,
							t_stack_node *cheapest_node, t_bench *bench)
{
	while (*a != cheapest_node->target_node && *b != cheapest_node)
		rrr(a, b, bench);
	set_current_position(*a);
	set_current_position(*b);
}

static void	move_nodes(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	t_stack_node	*cheapest_node;

	init_nodes(*a, *b);
	cheapest_node = return_cheapest(*b);
	if (cheapest_node->above_median && cheapest_node->target_node->above_median)
		rotate_both(a, b, cheapest_node, bench);
	else if (!(cheapest_node->above_median)
		&& !(cheapest_node->target_node->above_median))
		rev_rotate_both(a, b, cheapest_node, bench);
	finish_rotation(b, cheapest_node, 'b', bench);
	finish_rotation(a, cheapest_node->target_node, 'a', bench);
	pa(a, b, bench);
}

static void	rotate_smallest_top(t_stack_node **a, t_bench *bench)
{
	t_stack_node	*smallest;

	set_current_position(*a);
	smallest = find_smallest(*a);
	if (smallest->above_median)
		while (*a != smallest)
			ra(a, bench);
	else
		while (*a != smallest)
			rra(a, bench);
}

void	complex(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	int	len_a;

	len_a = stack_len(*a);
	if (len_a < 2 || is_sorted(*a))
		return ;
	if (len_a == 5)
	{
		handle_five(a, b, bench);
		return ;
	}
	while (len_a-- > 3)
		pb(b, a, bench);
	tiny_sort(a, bench);
	while (stack_len(*b) > 0)
	{
		init_nodes(*a, *b);
		move_nodes(a, b, bench);
	}
	rotate_smallest_top(a, bench);
}
