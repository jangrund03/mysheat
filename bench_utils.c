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

void	print_text(const char *text);
void	print_number(unsigned long number);

void	print_text(const char *text)
{
	int	length;

	length = 0;
	while (text[length])
		length++;
	write(2, text, (size_t)length);
}

void	print_number(unsigned long number)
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
