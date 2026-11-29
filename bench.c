/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jagrund <jagrund@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:27:37 by jagrund           #+#    #+#             */
/*   Updated: 2026/11/19 20:33:15 by jagrund          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*strategy_name(int algo, double disorder);
void				print_benchmark(t_bench *bench, int algo);

static const char	*strategy_name(int algo, double disorder)
{
	if (algo == 2)
		return ("Simple / O(n²)");
	if (algo == 3)
		return ("Medium / O(n√n)");
	if (algo == 4)
		return ("Complex / O(n log n)");
	if (disorder < 0.2)
		return ("Adaptive / O(n²)");
	if (disorder < 0.5)
		return ("Adaptive / O(n√n)");
	return ("Adaptive / O(n log n)");
}

static void	print_disorder(double disorder)
{
	unsigned long	hundredths;

	print_text("[bench] disorder: ");
	hundredths = (unsigned long)(disorder * 10000.0 + 0.5);
	print_number(hundredths / 100);
	print_text(".");
	if (hundredths % 100 < 10)
		print_text("0");
	print_number(hundredths % 100);
	print_text("%\n");
}

static void	print_ops(t_bench *bench)
{
	print_text("[bench] sa: ");
	print_number(bench->counts[OP_SA]);
	print_text("  sb: ");
	print_number(bench->counts[OP_SB]);
	print_text("  ss: ");
	print_number(bench->counts[OP_SS]);
	print_text("  pa: ");
	print_number(bench->counts[OP_PA]);
	print_text("  pb: ");
	print_number(bench->counts[OP_PB]);
	print_text("\n[bench] ra: ");
	print_number(bench->counts[OP_RA]);
	print_text("  rb: ");
	print_number(bench->counts[OP_RB]);
	print_text("  rr: ");
	print_number(bench->counts[OP_RR]);
	print_text("  rra: ");
	print_number(bench->counts[OP_RRA]);
	print_text("  rrb: ");
	print_number(bench->counts[OP_RRB]);
	print_text("  rrr: ");
	print_number(bench->counts[OP_RRR]);
	print_text("\n");
}

void	print_benchmark(t_bench *bench, int algo)
{
	unsigned long	total;
	int				i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += bench->counts[i++];
	print_disorder(bench->disorder);
	print_text("[bench] strategy: ");
	print_text(strategy_name(algo, bench->disorder));
	print_text("\n[bench] total_ops: ");
	print_number(total);
	print_text("\n");
	print_ops(bench);
}
