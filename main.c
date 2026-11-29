/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jagrund <jagrund@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:27:37 by jagrund           #+#    #+#             */
/*   Updated: 2026/11/19 20:33:15 by jagrund          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	choose_algo(t_stack_node **a, t_stack_node **b, int algo,
				t_bench *bench);
void		free_stacks(t_stack_node **a, t_stack_node **b);

int	main(int argc, char **argv)
{
	t_ctx	ctx;

	init_ctx(&ctx);
	if (argc < 2)
		return (0);
	if (!parse_args(&ctx, argc, argv))
		return (0);
	load_stack(&ctx, argc, argv);
	if (ctx.bench_enabled)
	{
		ctx.bench.disorder = compute_disorder(ctx.a);
		ctx.bench_ptr = &ctx.bench;
	}
	if (stack_len(ctx.a) >= 2)
		choose_algo(&ctx.a, &ctx.b, ctx.algo, ctx.bench_ptr);
	if (ctx.bench_enabled)
		print_benchmark(&ctx.bench, ctx.algo);
	free_stacks(&ctx.a, &ctx.b);
	return (0);
}

void	free_stacks(t_stack_node **a, t_stack_node **b)
{
	free_stack(a);
	free_stack(b);
}

static void	choose_algo(t_stack_node **a, t_stack_node **b, int algo,
		t_bench *bench)
{
	if (algo == 2)
		simple(a, b, bench);
	else if (algo == 3)
		medium(a, b, bench);
	else if (algo == 4)
		complex(a, b, bench);
	else
		adaptive(a, b, bench);
}
