/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:46:02 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/19 17:38:34 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int	ft_get_char_count(char *path)
{
	char	c;
	int		fd;
	int		count;

	count = 0;
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (-1);
	while (read(fd, &c, 1) > 0)
		count++;
	close(fd);
	return (count);
}

void	ft_wall_check(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->rows)
	{
		x = 0;
		while (x < game->cols)
		{
			if (y == 0 || y == game->rows -1 || x == 0 || x == game->cols -1)
			{
				if (game->map[y][x] != '1')
				{
					ft_error("the map is not surrounded by walls.");
				}
			}
			x++;
		}
		y++;
	}
}

char	*ft_strdup(const char *src)
{
	int		len;
	char	*str;
	int		i;

	len = 0;
	while (src[len])
		len++;
	str = malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (src[i])
	{
		str[i] = src[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
