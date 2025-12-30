/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 19:38:20 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 22:10:27 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"
#include <stdlib.h>

int	close_game(t_game *game)
{
	if (game->map)
		ft_free_split(game->map);
	if (game->wall)
		mlx_destroy_image(game->mlx_ptr, game->wall);
	if (game->floor)
		mlx_destroy_image(game->mlx_ptr, game->floor);
	if (game->player)
		mlx_destroy_image(game->mlx_ptr, game->player);
	if (game->collect)
		mlx_destroy_image(game->mlx_ptr, game->collect);
	if (game->exit)
		mlx_destroy_image(game->mlx_ptr, game->exit);
	if (game->win_ptr)
		mlx_destroy_window(game->mlx_ptr, game->win_ptr);
	if (game->mlx_ptr)
	{
		mlx_destroy_display(game->mlx_ptr);
		free(game->mlx_ptr);
	}
	exit(0);
	return (0);
}

static void	ft_check_map_validity(t_game *game)
{
	char	**map_copy;

	if (!ft_is_rectangular(game))
		ft_error("Map is not rectangular");
	if (game->cols > 200 || game->rows > 200)
		ft_error("Map is too big! Max size: 200x200");
	ft_wall_check(game);
	ft_check_map_elements(game);
	map_copy = ft_copy_map(game);
	if (!map_copy)
		ft_error("Map copy failed");
	ft_fill(map_copy, game->p_x, game->p_y);
	ft_check_path(map_copy);
	ft_free_split(map_copy);
}

int	main(int argc, char **argv)
{
	t_game	game;
	char	*map_str;

	if (argc != 2 || !ft_bercontrol(argv[1]))
		ft_error("Invalid arguments or file extension");
	ft_init_game_struct(&game);
	map_str = ft_read_map_to_string(argv[1]);
	if (!map_str)
		ft_error("Could not read map file");
	ft_check_empty_line(map_str);
	game.map = ft_split(map_str);
	free(map_str);
	if (!game.map)
		ft_error("Map split failed");
	ft_check_map_validity(&game);
	game.mlx_ptr = mlx_init();
	game.win_ptr = mlx_new_window(game.mlx_ptr, game.cols * 64,
			game.rows * 64, "so_long");
	ft_init_images(&game);
	ft_render_map(&game);
	mlx_hook(game.win_ptr, 17, 0, close_game, &game);
	mlx_key_hook(game.win_ptr, handle_keypress, &game);
	mlx_loop(game.mlx_ptr);
	return (0);
}
