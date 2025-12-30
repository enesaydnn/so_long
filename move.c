/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 15:03:58 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/23 19:43:12 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"
#include <unistd.h>

static void	ft_apply_move(t_game *game, int new_x, int new_y)
{
	if (game->map[game->p_y][game->p_x] != 'E')
		game->map[game->p_y][game->p_x] = '0';
	game->p_x = new_x;
	game->p_y = new_y;
	if (game->map[game->p_y][game->p_x] != 'E')
		game->map[game->p_y][game->p_x] = 'P';
}

void	move_player(t_game *game, int new_x, int new_y)
{
	static int	step = 0;

	if (game->map[new_y][new_x] == '1')
		return ;
	if (game->map[new_y][new_x] == 'E' && game->c_count == 0)
	{
		if (game->c_count == 0)
		{
			write(1, "Finish\n", 7);
			close_game(game);
		}
	}
	if (game->map[new_y][new_x] == 'C')
		game->c_count--;
	ft_apply_move(game, new_x, new_y);
	step++;
	write(1, "Steps : ", 8);
	ft_putnbr(step);
	write(1, "\n", 1);
	ft_render_map(game);
}

int	handle_keypress(int keysym, t_game *game)
{
	if (keysym == 65307)
		close_game(game);
	if (keysym == 119)
		move_player(game, game->p_x, game->p_y - 1);
	if (keysym == 115)
		move_player(game, game->p_x, game->p_y + 1);
	if (keysym == 97)
		move_player(game, game->p_x - 1, game->p_y);
	if (keysym == 100)
		move_player(game, game->p_x + 1, game->p_y);
	return (0);
}
