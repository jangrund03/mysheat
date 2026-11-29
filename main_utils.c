/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jagrund <jagrund@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:27:37 by jagrund           #+#    #+#             */
/*   Updated: 2026/11/19 20:33:15 by jagrund          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_flag(char *arg);

void	init_ctx(t_ctx *ctx)
{
	int	i;

	ctx->a = NULL;
	ctx->b = NULL;
	ctx->bench.disorder = 0.0;
	i = 0;
	while (i < OP_COUNT)
		ctx->bench.counts[i++] = 0;
	ctx->bench_ptr = NULL;
	ctx->algo = 0;
	ctx->arg_start = 1;
	ctx->bench_enabled = false;
	ctx->strategy_selected = false;
}

bool	parse_args(t_ctx *ctx, int argc, char **argv)
{
	int	flag;

	while (ctx->arg_start < argc)
	{
		flag = get_flag(argv[ctx->arg_start]);
		if (flag == 1)
			ctx->bench_enabled = true;
		else if (flag >= 2)
		{
			if (ctx->strategy_selected)
				error_free(&ctx->a, NULL, false);
			ctx->algo = flag;
			ctx->strategy_selected = true;
		}
		else
			break ;
		ctx->arg_start++;
	}
	return (ctx->arg_start < argc);
}

void	load_stack(t_ctx *ctx, int argc, char **argv)
{
	char	**split;

	if (argc - ctx->arg_start == 1)
	{
		split = ft_split(argv[ctx->arg_start], ' ');
		if (!split)
			error_free(&ctx->a, NULL, false);
		stack_init(&ctx->a, split, true);
	}
	else
		stack_init(&ctx->a, argv + ctx->arg_start, false);
}

static int	get_flag(char *arg)
{
	if (!ft_strcmp(arg, "--bench"))
		return (1);
	else if (!ft_strcmp(arg, "--simple"))
		return (2);
	else if (!ft_strcmp(arg, "--medium"))
		return (3);
	else if (!ft_strcmp(arg, "--complex"))
		return (4);
	else if (!ft_strcmp(arg, "--adaptive"))
		return (5);
	else
		return (0);
}

