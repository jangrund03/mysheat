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
#include <limits.h>

t_stack_node	*find_highest(t_stack_node *stack);
t_stack_node	*find_smallest(t_stack_node *stack);
void			tiny_sort(t_stack_node **a, t_bench *bench);
void			handle_five(t_stack_node **a, t_stack_node **b, t_bench *bench);

t_stack_node	*find_highest(t_stack_node *stack)
{
	t_stack_node	*highest;
	int				highest_val;

	if (!stack)
		return (NULL);
	highest_val = stack->value;
	highest = stack;
	while (stack)
	{
		if (stack->value > highest_val)
		{
			highest = stack;
			highest_val = stack->value;
		}
		stack = stack->next;
	}
	return (highest);
}

t_stack_node	*find_smallest(t_stack_node *stack)
{
	t_stack_node	*smallest;
	int				smallest_val;

	if (!stack)
		return (NULL);
	smallest = stack;
	smallest_val = INT_MAX;
	while (stack)
	{
		if (stack->value < smallest_val)
		{
			smallest = stack;
			smallest_val = stack->value;
		}
		stack = stack->next;
	}
	return (smallest);
}

// handle 3
void	tiny_sort(t_stack_node **a, t_bench *bench)
{
	t_stack_node	*highest;

	highest = find_highest(*a);
	if (*a == highest)
		ra(a, 0, bench);
	else if ((*a)->next == highest)
		rra(a, 0, bench);
	if ((*a)->value > (*a)->next->value)
		sa(a, 0, bench);
}

void	handle_five(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	while (stack_len(*a) > 3)
	{
		init_nodes(*a, *b);
		finish_rotation(a, find_smallest(*a), 'a', bench);
		pb(b, a, false, bench);
	}
	tiny_sort(a, bench);
	while (stack_len(*b) > 0)
		pa(a, b, false, bench);
}
