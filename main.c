/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jagrund <jagrund@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:27:37 by jagrund           #+#    #+#             */
/*   Updated: 2026/11/19 20:33:15 by jagrund          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void		choose_algo(t_stack_node **a, t_stack_node **b, int algo,
					t_bench *bench);
static void		init_main(t_stack_node **a, t_stack_node **b,
					int *algo, int *arg_start);
static int		get_flag(char *arg);
static void		print_benchmark(t_bench *bench, int algo);
static void		print_text(const char *text);
static void		print_number(unsigned long number);
static const char	*strategy_name(int algo, double disorder);
void			free_stacks(t_stack_node **a, t_stack_node **b);

int	main(int argc, char **argv)
{
	t_stack_node	*a;
	t_stack_node	*b;
	t_bench			bench = {0};
	t_bench			*bench_ptr;
	int				algo;
	int				arg_start;
	int				flag;
	bool			bench_enabled;
	bool			strategy_selected;
	char			**split;

	init_main(&a, &b, &algo, &arg_start);
	if (argc < 2)
		return (0);
	bench_enabled = false;
	strategy_selected = false;
	while (arg_start < argc)
	{
		flag = get_flag(argv[arg_start]);
		if (flag == 1)
			bench_enabled = true;
		else if (flag >= 2)
		{
			if (strategy_selected)
				error_free(&a, NULL, false);
			algo = flag;
			strategy_selected = true;
		}
		else
			break ;
		arg_start++;
	}
	if (argc - arg_start <= 0)
		return (0);
	if (argc - arg_start == 1)
	{
		split = ft_split(argv[arg_start], ' ');
		if (!split)
			error_free(&a, NULL, false);
		stack_init(&a, split, true);
	}
	else
		stack_init(&a, argv + arg_start, false);
	bench_ptr = NULL;
	if (bench_enabled)
	{
		bench.disorder = compute_disorder(a);
		bench_ptr = &bench;
	}
	if (stack_len(a) >= 2)
		choose_algo(&a, &b, algo, bench_ptr);
	if (bench_enabled)
		print_benchmark(&bench, algo);
	free_stacks(&a, &b);
	return (0);
}

void	free_stacks(t_stack_node **a, t_stack_node **b)
{
	free_stack(a);
	free_stack(b);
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

static void	init_main(t_stack_node **a, t_stack_node **b,
				int *algo, int *arg_start)
{
	*a = NULL;
	*b = NULL;
	*algo = 0;
	*arg_start = 1;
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

static void	print_text(const char *text)
{
	int	length;

	length = 0;
	while (text[length])
		length++;
	write(2, text, (size_t)length);
}

static void	print_number(unsigned long number)
{
	char	digits[sizeof(unsigned long) * 3];
	int		length;

	length = 0;
	while (number > 0)
	{
		digits[length++] = (char)('0' + number % 10);
		number /= 10;
	}
	if (length == 0)
		digits[length++] = '0';
	while (length > 0)
		write(2, &digits[--length], 1);
}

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

static void	print_benchmark(t_bench *bench, int algo)
{
	unsigned long	total;
	unsigned long	hundredths;
	int				i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += bench->counts[i++];
	print_text("[bench] disorder: ");
	hundredths = (unsigned long)(bench->disorder * 10000.0 + 0.5);
	print_number(hundredths / 100);
	print_text(".");
	if (hundredths % 100 < 10)
		print_text("0");
	print_number(hundredths % 100);
	print_text("%\n[bench] strategy: ");
	print_text(strategy_name(algo, bench->disorder));
	print_text("\n[bench] total_ops: ");
	print_number(total);
	print_text("\n[bench] sa: ");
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
