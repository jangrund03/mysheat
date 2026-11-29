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

static void	pre_index(t_stack_node **stack);
static int	chunk_siz(int size);
static void	push_chunks(t_stack_node **a, t_stack_node **b, t_bench *bench);
static void	push_back(t_stack_node **a, t_stack_node **b, t_bench *bench);
void		medium(t_stack_node **a, t_stack_node **b, t_bench *bench);

static void	push_chunks(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	int	size;
	int	chunk_size;
	int	pushed;
	int	limit;

	size = stack_len(*a);
	chunk_size = size / chunk_siz(size) + 1;
	pushed = 0;
	limit = chunk_size;
	while (pushed < size)
	{
		if ((*a)->pre_index < limit)
		{
			pb(b, a, 0, bench);
			pushed++;
			if ((*b)->pre_index > limit - chunk_size / 2)
				rb(b, 0, bench);
		}
		else
			ra(a, 0, bench);
		if (pushed >= limit)
			limit += chunk_size;
	}
}

static void	push_back(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	t_stack_node	*max;

	while (stack_len(*b) > 0)
	{
		set_current_position(*b);
		max = find_highest(*b);
		finish_rotation(b, max, 'b', bench);
		pa(a, b, 0, bench);
	}
}

static int	chunk_siz(int size)
{
	int	count;

	count = 1;
	while ((size_t)2 * (size_t)count * (size_t)count
		< (size_t)size)
		count++;
	return (count);
}

static void	pre_index(t_stack_node **stack)
{
	t_stack_node	*inner;
	t_stack_node	*outer;
	int				index;

	if (!stack || !(*stack))
		return ;
	outer = *stack;
	while (outer)
	{
		index = 0;
		inner = *stack;
		while (inner)
		{
			if (inner->value < outer->value)
				index++;
			inner = inner->next;
		}
		outer->pre_index = index;
		outer = outer->next;
	}
}

void	medium(t_stack_node **a, t_stack_node **b, t_bench *bench)
{
	int	len;

	len = stack_len(*a);
	if (len < 2 || is_sorted(*a))
		return ;
	if (len <= 5)
	{
		handle_five(a, b, bench);
		return ;
	}
	pre_index(a);
	push_chunks(a, b, bench);
	push_back(a, b, bench);
}
