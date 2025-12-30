/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 21:54:08 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 22:18:37 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"

void	ft_init_images(t_game *game)
{
	int	height;
	int	width;

	game->wall = mlx_xpm_file_to_image(game->mlx_ptr,
			"textures/wall.xpm", &width, &height);
	game->floor = mlx_xpm_file_to_image(game->mlx_ptr,
			"textures/floor.xpm", &width, &height);
	game->collect = mlx_xpm_file_to_image(game->mlx_ptr,
			"textures/collect.xpm", &width, &height);
	game->player = mlx_xpm_file_to_image(game->mlx_ptr,
			"textures/player.xpm", &width, &height);
	game->exit = mlx_xpm_file_to_image(game->mlx_ptr,
			"textures/exit.xpm", &width, &height);
	if (!game->floor || !game->wall || !game->collect
		|| !game->player || !game->exit)
		ft_error("Image load failed");
}

static void	ft_put_tile(t_game *game, char c, int x, int y)
{
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
		game->floor, x * 64, y * 64);
	if (c == '1')
		mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
			game->wall, x * 64, y * 64);
	if (c == 'P')
		mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
			game->player, x * 64, y * 64);
	if (c == 'C')
		mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
			game->collect, x * 64, y * 64);
	if (c == 'E')
		mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
			game->exit, x * 64, y * 64);
	if (x == game->p_x && y == game->p_y)
		mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
			game->player, x * 64, y * 64);
}

void	ft_render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			ft_put_tile(game, game->map[y][x], x, y);
			x++;
		}
		y++;
	}
}
