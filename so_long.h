/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 13:04:06 by enesaydi          #+#    #+#             */
/*   Updated: 2025/12/21 17:01:24 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

typedef struct s_game
{
	char	**map;
	void	*mlx_ptr;
	void	*win_ptr;
	void	*wall;
	void	*floor;
	void	*player;
	void	*collect;
	void	*exit;
	int		rows;
	int		cols;
	int		p_count;
	int		e_count;
	int		c_count;
	int		p_x;
	int		p_y;
}	t_game;

int		ft_strlen(const char *str);
int		ft_bercontrol(char *str);
int		ft_strnewline(char *str);
int		ft_get_char_count(char *path);
int		ft_is_rectangular(t_game *game);
int		close_game(t_game *game);
int		handle_keypress(int keysym, t_game *game);
int		close_game(t_game *game);

void	ft_wall_check(t_game *game);
void	ft_putnbr(int nbr);
void	ft_error(char *str);
void	ft_free_split(char **split);
void	ft_check_empty_line(char *map_str);
void	ft_check_map_elements(t_game *game);
void	ft_init_game_struct(t_game *game);
void	ft_fill(char **map, int x, int y);
void	ft_check_path(char **map_copy);
void	ft_init_images(t_game *game);
void	ft_render_map(t_game *game);
void	move_player(t_game *game, int new_x, int new_y);

char	**ft_split(char *str);
char	*ft_read_map_to_string(char *path);
char	*ft_strdup(const char *src);
char	**ft_copy_map(t_game *game);

#endif
