/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:48:34 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 22:03:49 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

static int	ft_isspace(char c)
{
	if (c == 32 || c == 9 || c == 10)
	{
		return (1);
	}
	return (0);
}

static int	ft_wordcount(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		while (str[i] && ft_isspace(str[i]))
		{
			i++;
		}
		if (str[i])
		{
			count++;
			while (str[i] && !ft_isspace(str[i]))
			{
				i++;
			}
		}
	}
	return (count);
}

static char	*ft_copyword(char *str, int start, int end)
{
	char	*word;
	int		i;

	i = 0;
	word = malloc(sizeof(char) * (end - start + 1));
	if (!word)
	{
		return (NULL);
	}
	while (start < end)
	{
		word[i] = str[start];
		i++;
		start++;
	}
	word[i] = '\0';
	return (word);
}

void	ft_free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

char	**ft_split(char *str)
{
	char	**result;
	int		i;
	int		j;
	int		start;

	result = malloc(sizeof(char *) * (ft_wordcount(str) + 1));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		start = i;
		while (str[i] && !ft_isspace(str[i]))
			i++;
		if (start < i)
			result[j] = ft_copyword(str, start, i);
		if (start < i && !result[j++])
			return (ft_free_split(result), NULL);
	}
	result[j] = NULL;
	return (result);
}
