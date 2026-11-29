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

void		stack_init(t_stack_node **a, char **argv, bool flag_argc_2);
static void	read_sign(const char *str, int *i, int *negative);
static int	store_value(unsigned long num, int negative, int *value);
static int	parse_int(const char *str, int *value);
static int	read_digits(const char *str, int *i,
				unsigned long limit, unsigned long *num);

static int	read_digits(const char *str, int *i,
				unsigned long limit, unsigned long *num)
{
	*num = 0;
	while (str[*i] >= '0' && str[*i] <= '9')
	{
		if (*num > (limit - (unsigned long)(str[*i] - '0')) / 10)
			return (1);
		*num = *num * 10 + (unsigned long)(str[*i] - '0');
		(*i)++;
	}
	return (str[*i] != '\0');
}

static void	read_sign(const char *str, int *i, int *negative)
{
	*i = 0;
	*negative = 0;
	if (str[*i] == '+')
		(*i)++;
	else if (str[*i] == '-')
	{
		*negative = 1;
		(*i)++;
	}
}

static int	store_value(unsigned long num, int negative, int *value)
{
	if (negative)
	{
		if (num == (unsigned long)INT_MAX + 1)
			*value = INT_MIN;
		else
			*value = -(int)num;
	}
	else
		*value = (int)num;
	return (0);
}

static int	parse_int(const char *str, int *value)
{
	unsigned long	num;
	unsigned long	limit;
	int				negative;
	int				i;

	read_sign(str, &i, &negative);
	limit = (unsigned long)INT_MAX + (unsigned long)negative;
	if (read_digits(str, &i, limit, &num))
		return (1);
	return (store_value(num, negative, value));
}

void	stack_init(t_stack_node **a, char **av, bool flag_argc_2)
{
	t_stack_node	*last;
	int				numb;
	int				i;

	last = find_last_node(*a);
	i = 0;
	while (av[i])
	{
		if (error_syntax(av[i]))
			error_free(a, av, flag_argc_2);
		if (parse_int(av[i], &numb))
			error_free(a, av, flag_argc_2);
		if (error_repetition(*a, numb))
			error_free(a, av, flag_argc_2);
		if (append_node(a, &last, numb))
			error_free(a, av, flag_argc_2);
		i++;
	}
	if (flag_argc_2)
		free_matrix(av);
}
