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

static char	*copy_word(const char *str, char sep, int *consumed);
int			count_words(char *str, char sep);
static void	free_partial(char **words, int count);
char		**ft_split(char *str, char sep);

int	count_words(char *str, char sep)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str && str[i])
	{
		while (str[i] == sep)
			i++;
		if (str[i])
			count++;
		while (str[i] && str[i] != sep)
			i++;
	}
	return (count);
}

static void	free_partial(char **words, int count)
{
	while (count-- > 0)
		free(words[count]);
	free(words);
}

static char	*copy_word(const char *str, char sep, int *consumed)
{
	int		len;
	int		i;
	char	*word;

	while (*str == sep)
		str++;
	len = 0;
	while (str[len] && str[len] != sep)
		len++;
	word = malloc((size_t)len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = str[i];
		i++;
	}
	word[len] = '\0';
	*consumed = len;
	while (str[*consumed] == sep)
		(*consumed)++;
	return (word);
}

char	**ft_split(char *str, char sep)
{
	char	**words;
	int		count;
	int		i;
	int		consumed;

	count = count_words(str, sep);
	if (count == 0)
		return (NULL);
	words = malloc(sizeof(char *) * ((size_t)count + 1));
	if (!words)
		return (NULL);
	i = 0;
	while (i < count)
	{
		words[i] = copy_word(str, sep, &consumed);
		if (!words[i])
			return (free_partial(words, i), NULL);
		str += consumed;
		i++;
	}
	words[i] = NULL;
	return (words);
}
