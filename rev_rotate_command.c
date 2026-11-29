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

static void	reverse_rotate(t_stack_node **stack);
void		rra(t_stack_node **a, bool checker, t_bench *bench);
void		rrb(t_stack_node **b, bool checker, t_bench *bench);
void		rrr(t_stack_node **a, t_stack_node **b, bool checker,
				t_bench *bench);

static void	reverse_rotate(t_stack_node **stack)
{
	t_stack_node	*first;
	t_stack_node	*last;
	t_stack_node	*before_last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = find_last_node(first);
	before_last = last->prev;
	before_last->next = NULL;
	last->prev = NULL;
	last->next = first;
	first->prev = last;
	*stack = last;
}

void	rra(t_stack_node **a, bool checker, t_bench *bench)
{
	reverse_rotate(a);
	bench_count(bench, OP_RRA);
	if (!checker)
		write(1, "rra\n", 4);
}

void	rrb(t_stack_node **b, bool checker, t_bench *bench)
{
	reverse_rotate(b);
	bench_count(bench, OP_RRB);
	if (!checker)
		write(1, "rrb\n", 4);
}

void	rrr(t_stack_node **a, t_stack_node **b, bool checker, t_bench *bench)
{
	reverse_rotate(a);
	reverse_rotate(b);
	bench_count(bench, OP_RRR);
	if (!checker)
		write(1, "rrr\n", 4);
}
