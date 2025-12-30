/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 16:33:10 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 21:53:12 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

char	**ft_copy_map(t_game *game)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (game->rows + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < game->rows)
	{
		copy[i] = ft_strdup(game->map[i]);
		if (!copy[i])
		{
			ft_free_split(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

void	ft_fill(char **map, int x, int y)
{
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	map[y][x] = 'F';
	ft_fill(map, x + 1, y);
	ft_fill(map, x - 1, y);
	ft_fill(map, x, y + 1);
	ft_fill(map, x, y - 1);
}

void	ft_check_path(char **map_copy)
{
	int	x;
	int	y;

	y = 0;
	while (map_copy[y])
	{
		x = 0;
		while (map_copy[y][x])
		{
			if (map_copy[y][x] == 'C' || map_copy[y][x] == 'E')
				ft_error("No valid path to all items or exit!");
			x++;
		}
		y++;
	}
}
