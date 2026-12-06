#ifndef FT_SHMUP_H
# define FT_SHMUP_H


# include <ncurses.h>
# include <sys/time.h>
# include <time.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define MAX_WIDTH 			90

# define MENU_HEIGHT		5
# define MENU_WIDTH			MAX_WIDTH

# define GAME_HEIGHT		20
# define GAME_WIDTH			MAX_WIDTH

# define PAUSE_HEIGHT		GAME_HEIGHT/3
# define PAUSE_WIDTH		GAME_WIDTH/3

# define GAMEOVER_HEIGHT	7
# define GAMEOVER_WIDTH		GAME_WIDTH/2

# define MAX_FPS			60

# define TIME_BETWEEN_WAVES 300
# define ENEMIES_ARRAY_SIZE 100
# define FRIENDS_ARRAY_SIZE 30

# define BACKGROUND_ARRAY_SIZE 100
# define BASE_HP 10

# define DEFAULT_ENEMY_SPEED	240
# define DEFAULT_BULLET_SPEED	160
# define DEFAULT_SHOOTING_RATE	720

# define MEMORY_ERROR_MSG "Please adjust window size to at least 90x30\n"
# define ERR_NOCOLORS "Your terminal does not support color\n"
# define ERR_RESIZED "Terminal was adjusted\n"

// === ENUMS ==

typedef enum e_entity_type
{
	PLAYER = 0,
	ENEMY,
	PLAYER_LASER,
	ENEMY_LASER,
	BACKGROUND
}	t_entity_type;

typedef enum e_game_status
{
	RUNNING = 0,
	PAUSED,
	OVER,
	STOPPED
}	t_game_status;

// == STRUCTS ==

typedef struct s_xy
{
	int	x;
	int	y;
}	t_xy;

typedef struct s_weapon
{
	unsigned int	speed;
	unsigned int	active;
	unsigned int	shooting_rate;
	char			sprite;
}			t_weapon;

typedef struct s_game_stat
{
	long long		start_time;
	unsigned int	hp;
	unsigned int	n_kills;
}	t_game_stat;

typedef struct s_entity
{
	t_entity_type	type;
	t_weapon		weapon;
	t_xy			position;
	t_xy			direction;
	int				speed;
	int				active;
	char			sprite;
}	t_entity;

typedef struct s_board
{
	t_entity		enemies[ENEMIES_ARRAY_SIZE];
	t_entity		friends[FRIENDS_ARRAY_SIZE];
	t_entity		background[BACKGROUND_ARRAY_SIZE];
	int				entity_counter;
}	t_board;

typedef struct s_boss
{
	t_xy			position;  /* 5列×3行の機体の左上。 */
	unsigned int	hp;
	unsigned int	ticks;
	int				appeared;  /* 撃破後に同じゲームで再出現するのを防ぐ。 */
}	t_boss;

typedef struct s_game
{
	t_game_stat		stat;
	t_boss			boss;
	t_game_status	status;
	t_entity		player;
	t_board			board;
	long long		fps_start_time;
	long long		last_frame_time;
	double			fps;
	unsigned int	frame_counter;
}	t_game;

typedef struct s_windows
{
	WINDOW	*gamewin;
	WINDOW	*menuwin;
	WINDOW	*pausewin;
	WINDOW	*gameoverwin;
}	t_windows;
// input
void		handle_input(t_game *game);

// enenmy
void		set_enemy_badguy1(t_entity *entity);

// player
void		set_player1(t_entity *player);

// bullet
void		set_bullet1(t_entity shooter, t_entity *bullet);
void		set_enemy_bullet1(t_entity shooter, t_entity *bullet);

// background
void		set_background(t_entity *slot);
void		set_background_randpos(t_entity *slot);

// time_utils
long long	time_in_milliseconds(void);
long long	time_in_us(void);

// rand_utils
int			randint(int min, int max);
double		randfloat(int min, int max);

// core
void		game_init(t_game *game);
void		boss_check_hits(t_game *game);
void		boss_update(t_game *game);
void		boss_render(const t_boss *boss, WINDOW *win);
int			game_shoot(t_game *game, t_entity shooter, void (*set_bullet)(t_entity shooter, t_entity *bullet));
int			game_add_enemy(t_game *game);
void		game_update(t_game *game);
void		game_update_player_position(t_game *game, int x, int y);

// entity
int			entity_advance(t_entity *entity);
int			entity_check_collision(t_entity entity, t_entity other);
void		entity_set_weapon(t_entity *entity, char sprite, int speed);

// renderer
void		game_render(t_game *game, WINDOW *gamewin);
void		gameover_render(t_game *game, WINDOW *gameoverwin);
void		menu_render(t_game *game, WINDOW *menuwin);
void		pause_render(WINDOW *pausewin);


#endif
