#include "ft_shmup.h"

void	gameover_render(t_game *game, WINDOW *gameoverwin)
{
	size_t		score = 0;
	long long	cur_time = time_in_milliseconds() - game->stat.start_time;

	score = game->stat.n_kills * 100;
	werase(gameoverwin);
	wborder(gameoverwin, 0, 0, 0, 0, 0, 0, 0, 0);
	const char *title = game->boss.appeared && game->boss.hp == 0 ? "VICTORY!" : "GAME OVER";
	mvwaddstr(gameoverwin, 1, (GAMEOVER_WIDTH - (int)strlen(title)) / 2, title);
	mvwprintw(gameoverwin, 3, 2, "score: %zu", score);
	mvwprintw(gameoverwin, 3, 18, "kills: %-4u", game->stat.n_kills);
	mvwprintw(gameoverwin, 3, 32, "time: %lld:%02lld", cur_time / 60000, (cur_time / 1000) % 60);
	mvwprintw(gameoverwin, 5, (GAMEOVER_WIDTH - 35) / 2, "Press [R] to Restart or [Q] to Quit");
	wrefresh(gameoverwin);
}

void	pause_render(WINDOW *pausewin)
{
	werase(pausewin);
	wborder(pausewin, 0, 0, 0, 0, 0, 0, 0, 0);
	mvwprintw(pausewin, PAUSE_HEIGHT - PAUSE_HEIGHT / 2 - 1, PAUSE_WIDTH - PAUSE_WIDTH / 2 - 3, "PAUSED");
	wrefresh(pausewin);
}

void	menu_render(t_game *game, WINDOW *menuwin)
{
	long long	current_timestamp = time_in_milliseconds();
	long long	cur_time = current_timestamp - game->stat.start_time;
	size_t		score = game->stat.n_kills * 100;

	if (current_timestamp - game->fps_start_time >= 1000.)
	{
		game->fps = game->frame_counter;
		game->frame_counter = 0;
		game->fps_start_time = current_timestamp;
	}
	werase(menuwin);
	mvwprintw(menuwin, 1, 20, "fps: %-7.f", game->fps);
	mvwprintw(menuwin, 1, 40, "score: %zu", score);
	mvwprintw(menuwin, 1, 60, "HP: %u", game->stat.hp);
	mvwprintw(menuwin, 3, 20, "entities: %-4d", game->board.entity_counter);
	mvwprintw(menuwin, 3, 40, "kills: %-4u", game->stat.n_kills);
	mvwprintw(menuwin, 3, 60, "time: %lld:%02lld", cur_time / 60000, (cur_time / 1000) % 60);
	wrefresh(menuwin);
}

static void	_render_entities(t_game *game, WINDOW *gamewin)
{
	t_entity current;
	
	for (int i = 0; i < BACKGROUND_ARRAY_SIZE; ++i)
	{
		current = game->board.background[i];
		int random_color = randint(4, 6);
		wattron(gamewin, COLOR_PAIR(random_color) | A_DIM);
		if(current.active)
			mvwaddch(gamewin, current.position.y, current.position.x, current.sprite);
		wattroff(gamewin, COLOR_PAIR(random_color) | A_DIM);
	}
	
	wattron(gamewin, COLOR_PAIR(1));
	for (int i = 0; i < FRIENDS_ARRAY_SIZE; ++i)
	{
		current = game->board.friends[i];
		if(current.active)
			mvwaddch(gamewin, current.position.y, current.position.x, current.sprite);
	}
	wattroff(gamewin, COLOR_PAIR(1));
	for (int i = 0; i < ENEMIES_ARRAY_SIZE; ++i)
	{
		current = game->board.enemies[i];
		if(current.active && current.type == ENEMY_LASER)
		{
			wattron(gamewin, COLOR_PAIR(2) | A_BOLD);
			mvwaddch(gamewin, current.position.y, current.position.x, current.sprite);
			wattroff(gamewin, COLOR_PAIR(2) | A_BOLD | A_DIM);
		}
	}
	for (int i = 0; i < ENEMIES_ARRAY_SIZE; ++i)
	{
		current = game->board.enemies[i];
		if(current.active && current.type == ENEMY)
		{
			wattron(gamewin, COLOR_PAIR(3) | A_BOLD);
			mvwaddch(gamewin, current.position.y, current.position.x, current.sprite);
			wattroff(gamewin, COLOR_PAIR(3) | A_BOLD | A_DIM);
		}
	}
}

void    game_render(t_game *game, WINDOW *gamewin)
{
	werase(gamewin);
	wborder(gamewin, 0, 0, 0, 0, 0, 0, 0, 0);

	_render_entities(game, gamewin);
	boss_render(&game->boss, gamewin);

    wattron(gamewin, COLOR_PAIR(7) | A_BOLD);
	mvwaddch(
		gamewin,
		game->player.position.y,
		game->player.position.x,
		game->player.sprite
	);
    wattroff(gamewin, COLOR_PAIR(7) | A_BOLD);

	wrefresh(gamewin);
}
