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

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack_node
{
	int					value;
	int					current_position;
	int					push_price;
	bool				above_median;
	bool				cheapest;
	int					pre_index;
	struct s_stack_node	*target_node;
	struct s_stack_node	*next;
	struct s_stack_node	*prev;
}				t_stack_node;

typedef enum e_operation
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}				t_operation;

typedef struct s_bench
{
	double			disorder;
	unsigned long	counts[OP_COUNT];
}				t_bench;

typedef struct s_ctx
{
	t_stack_node	*a;
	t_stack_node	*b;
	t_bench			bench;
	t_bench			*bench_ptr;
	int				algo;
	int				arg_start;
	bool			bench_enabled;
	bool			strategy_selected;
}	t_ctx;

// main.c
void			free_stacks(t_stack_node **a, t_stack_node **b);
// static void	choose_algo(t_stack_node **a, t_stack_node **b, int algo,
// 					t_bench *bench);

// main_utils.c
void			init_ctx(t_ctx *ctx);
bool			parse_args(t_ctx *ctx, int argc, char **argv);
void			load_stack(t_ctx *ctx, int argc, char **argv);
// static int	get_flag(char *arg);

// adaptive.c
void			adaptive(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static bool	sort_small(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static void	sort_by_disorder(t_stack_node **a, t_stack_node **b,
// 					t_bench *bench, double dis);

// bench.c
void			print_benchmark(t_bench *bench, int algo);
// static const char	*strategy_name(int algo, double disorder);
// static void	print_disorder(double disorder);
// static void	print_ops(t_bench *bench);

// bench_utils.c
void			print_text(const char *text);
void			print_number(unsigned long number);

// complex.c
void			complex(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static void	move_nodes(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static void	rotate_both(t_stack_node **a, t_stack_node **b,
// 					t_stack_node *cheapest_node, t_bench *bench);
// static void	rev_rotate_both(t_stack_node **a, t_stack_node **b,
// 					t_stack_node *cheapest_node, t_bench *bench);

// medium.c
void			medium(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static void	pre_index(t_stack_node **stack);
// static int	chunk_siz(int size);
// static void	push_chunks(t_stack_node **a, t_stack_node **b, t_bench *bench);
// static void	push_back(t_stack_node **a, t_stack_node **b, t_bench *bench);

// simple.c
void			simple(t_stack_node **stack, t_stack_node **empty,
					t_bench *bench);
// static int	bubble_pass(t_stack_node **a, t_bench *bench);

// tiny_sort.c
void			tiny_sort(t_stack_node **a, t_bench *bench);
void			handle_five(t_stack_node **a, t_stack_node **b, t_bench *bench);
t_stack_node	*find_smallest(t_stack_node *stack);
t_stack_node	*find_highest(t_stack_node *stack);

// push_swap_commands.c
void			finish_rotation(t_stack_node **s, t_stack_node *top, char here,
					t_bench *bench);
void			bench_count(t_bench *bench, t_operation operation);

// push_swap_init.c
void			init_nodes(t_stack_node *a, t_stack_node *b);
void			set_current_position(t_stack_node *stack);
void			set_price(t_stack_node *a, t_stack_node *b);
void			set_cheapest(t_stack_node *b);
// static void	set_target_node(t_stack_node *a, t_stack_node *b);

// error_utils.c
int				error_syntax(char *str_nbr);
int				error_repetition(t_stack_node *a, int nbr);
void			free_stack(t_stack_node **stack);
void			free_matrix(char **argv);
void			error_free(t_stack_node **a, char **argv, bool flag_argc_2);

// stack_init.c
void			stack_init(t_stack_node **a, char **av, bool flag_argc_2);
// static void	read_sign(const char *str, int *i, int *negative);
// static int	read_digits(const char *str, int *i,
// 					unsigned long limit, unsigned long *num);
// static int	store_value(unsigned long num, int negative, int *value);
// static int	parse_int(const char *str, int *value);

// node_utils.c
int				append_node(t_stack_node **stack, t_stack_node **last,
					int numb);
t_stack_node	*find_last_node(t_stack_node *head);
int				stack_len(t_stack_node *stack);
int				is_sorted(t_stack_node *stack);
t_stack_node	*return_cheapest(t_stack_node *stack);

// split.c
char			**ft_split(char *str, char sep);
int				count_words(char *str, char sep);
// static void	free_partial(char **words, int count);
// static char	*copy_word(const char *str, char sep, int *consumed);

// rotate_command.c
void			ra(t_stack_node **a, bool checker, t_bench *bench);
void			rb(t_stack_node **b, bool checker, t_bench *bench);
void			rr(t_stack_node **a, t_stack_node **b, bool checker,
					t_bench *bench);
// static void	rotate(t_stack_node **stack);

// swap_command.c
void			sa(t_stack_node **a, bool checker, t_bench *bench);
void			sb(t_stack_node **b, bool checker, t_bench *bench);
void			ss(t_stack_node **a, t_stack_node **b, bool checker,
					t_bench *bench);
// static void	swap(t_stack_node **head);

// rev_rotate_command.c
void			rra(t_stack_node **a, bool checker, t_bench *bench);
void			rrb(t_stack_node **b, bool checker, t_bench *bench);
void			rrr(t_stack_node **a, t_stack_node **b, bool checker,
					t_bench *bench);
// static void	reverse_rotate(t_stack_node **stack);

// push_command.c
void			pa(t_stack_node **a, t_stack_node **b, bool checker,
					t_bench *bench);
void			pb(t_stack_node **b, t_stack_node **a, bool checker,
					t_bench *bench);
// static void	push(t_stack_node **src, t_stack_node **dest);

// disorder.c
double			compute_disorder(t_stack_node *stack);

// ft_strcmp.c
int				ft_strcmp(char *s1, char *s2);

#endif
