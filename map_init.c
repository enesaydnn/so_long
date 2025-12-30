/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 02:30:13 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 19:27:39 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

void	ft_init_game_struct(t_game *game)
{
	game->map = NULL;
	game->wall = NULL;
	game->floor = NULL;
	game->player = NULL;
	game->collect = NULL;
	game->exit = NULL;
	game->rows = 0;
	game->cols = 0;
	game->p_count = 0;
	game->e_count = 0;
	game->c_count = 0;
	game->p_x = 0;
	game->p_y = 0;
}

char	*ft_read_map_to_string(char *path)
{
	int		fd;
	int		size;
	char	*buffer;

	size = ft_get_char_count(path);
	if (size <= 0)
		ft_error("file is empty or invalid");
	buffer = malloc(sizeof(char) * (size + 1));
	if (!buffer)
		return (NULL);
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		free(buffer);
		return (NULL);
	}
	read(fd, buffer, size);
	buffer[size] = '\0';
	close(fd);
	return (buffer);
}

void	ft_check_empty_line(char *map_str)
{
	int	i;

	i = 0;
	if (map_str[0] == '\n')
		ft_error("The map starts on a new line.");
	while (map_str[i])
	{
		if (map_str[i] == '\n' && map_str[i + 1] == '\n')
			ft_error("map hole");
		i++;
	}
	if (map_str[i - 1] == '\n')
		ft_error("There is a new line at the end of the map.");
}

int	ft_is_rectangular(t_game *game)
{
	int	i;

	if (!game->map || !game->map[0])
		return (0);
	game->cols = ft_strlen(game->map[0]);
	i = 1;
	while (game->map[i])
	{
		if (ft_strlen(game->map[i]) != game->cols)
		{
			return (0);
		}
		i++;
	}
	game->rows = i;
	return (1);
}

void	ft_check_map_elements(t_game *game)
{
	int	x;
	int	y;

	y = -1;
	while (game->map[++y])
	{
		x = -1;
		while (game->map[y][++x])
		{
			if (game->map[y][x] == 'P')
			{
				game->p_count++;
				game->p_x = x;
				game->p_y = y;
			}
			else if (game->map[y][x] == 'E')
				game->e_count++;
			else if (game->map[y][x] == 'C')
				game->c_count++;
			else if (game->map[y][x] != '1' && game->map[y][x] != '0')
				ft_error("invalid character");
		}
	}
	if (game->p_count != 1 || game->e_count != 1 || game->c_count < 1)
		ft_error("Incorrect map elements");
}
