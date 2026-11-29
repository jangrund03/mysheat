#include "push_swap.h"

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

char	**ft_split(char *str, char sep)
{
	char	**words;
	int		count;
	int		i;
	int		start;
	int		len;

	count = count_words(str, sep);
	if (count == 0)
		return (NULL);
	words = malloc(sizeof(char *) * ((size_t)count + 1));
	if (!words)
		return (NULL);
	i = 0;
	while (i < count)
	{
		while (*str == sep)
			str++;
		start = 0;
		while (str[start] && str[start] != sep)
			start++;
		len = start;
		words[i] = malloc((size_t)len + 1);
		if (!words[i])
			return (free_partial(words, i), NULL);
		while (len-- > 0)
			words[i][len] = str[len];
		words[i][start] = '\0';
		str += start;
		i++;
	}
	words[i] = NULL;
	return (words);
}
