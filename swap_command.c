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

static void		swap(t_stack_node **head);
void			sa(t_stack_node **a, bool checker, t_bench *bench);
void			sb(t_stack_node **b, bool checker, t_bench *bench);
void			ss(t_stack_node **a, t_stack_node **b, bool checker,
					t_bench *bench);

static void	swap(t_stack_node **head)
{
	t_stack_node	*first;
	t_stack_node	*second;
	t_stack_node	*third;

	if (!head || !*head || !(*head)->next)
		return ;
	first = *head;
	second = first->next;
	third = second->next;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	first->next = third;
	if (third)
		third->prev = first;
	*head = second;
}

void	sa(t_stack_node **a, bool checker, t_bench *bench)
{
	swap(a);
	bench_count(bench, OP_SA);
	if (!checker)
		write(1, "sa\n", 3);
}

void	sb(t_stack_node **b, bool checker, t_bench *bench)
{
	swap(b);
	bench_count(bench, OP_SB);
	if (!checker)
		write(1, "sb\n", 3);
}

void	ss(t_stack_node **a, t_stack_node **b, bool checker, t_bench *bench)
{
	swap(a);
	swap(b);
	bench_count(bench, OP_SS);
	if (!checker)
		write(1, "ss\n", 3);
}
