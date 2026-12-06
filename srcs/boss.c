#include "ft_shmup.h"

enum {
	BOSS_WIDTH = 5, BOSS_HEIGHT = 3, BOSS_HP = 10,
	KILLS_TO_SPAWN = 10, DODGE_INTERVAL = 12, SHOT_INTERVAL = MAX_FPS
};

static int	inside_boss(const t_boss *boss, t_xy cell)
{
	return (cell.x >= boss->position.x && cell.x < boss->position.x + BOSS_WIDTH
		&& cell.y >= boss->position.y && cell.y < boss->position.y + BOSS_HEIGHT);
}

void	boss_check_hits(t_game *game)
{
	t_boss *boss = &game->boss;

	if (boss->hp == 0 || game->status != RUNNING)
		return ;
	if (inside_boss(boss, game->player.position))
	{
		game->stat.hp = 0;
		game->status = OVER;
		return ;
	}
	for (int i = 0; i < FRIENDS_ARRAY_SIZE; i++)
	{
		t_entity *bullet = &game->board.friends[i];
		if (bullet->active && inside_boss(boss, bullet->position))
		{
			bullet->active = 0;
			game->board.entity_counter--;
			boss->hp--;
			if (boss->hp == 0)
			{
				game->board.entity_counter--;
				game->stat.n_kills++;
				game->status = OVER;  /* 最後の一発で戦闘を終え、結果画面へ進む。 */
				return ;
			}
		}
	}
}

static int	clear_rows(const int shot_row[GAME_HEIGHT], int top)
{
	for (int row = top; row < top + BOSS_HEIGHT; row++)
		if (shot_row[row])
			return (0);
	return (1);
}

static void	dodge_incoming_shots(t_game *game)
{
	t_boss *boss = &game->boss;
	const t_entity *nearest = NULL;
	int shot_row[GAME_HEIGHT] = {0};

	for (int i = 0; i < FRIENDS_ARRAY_SIZE; i++)
	{
		const t_entity *shot = &game->board.friends[i];
		int row = shot->position.y;
		if (!shot->active || shot->direction.x <= 0 || shot->direction.y != 0
			|| row < 1 || row >= GAME_HEIGHT - 1
			|| shot->position.x >= boss->position.x + BOSS_WIDTH)
			continue ;
		shot_row[row] = 1;
		if (shot->position.x < boss->position.x && row >= boss->position.y
			&& row < boss->position.y + BOSS_HEIGHT
			&& (!nearest || shot->position.x > nearest->position.x))
			nearest = shot;
	}
	if (!nearest)
		return ;
	/* 近い移動先から調べる。同じ距離なら下を先に試す。 */
	int fallback = boss->position.y;
	for (int distance = 1; distance <= BOSS_HEIGHT; distance++)
	{
		for (int direction = 1; direction >= -1; direction -= 2)
		{
			int top = boss->position.y + direction * distance;
			if (top < 1 || top + BOSS_HEIGHT > GAME_HEIGHT - 1
				|| (nearest->position.y >= top && nearest->position.y < top + BOSS_HEIGHT))
				continue ;
			if (clear_rows(shot_row, top))
			{
				boss->position.y = top;
				return ;
			}
			if (fallback == boss->position.y)
				fallback = top;
		}
	}
	/* どの候補にも別の弾が向かっているときは、一番近い弾だけでもかわす。 */
	boss->position.y = fallback;
}

static void	fire_from_center(t_game *game)
{
	t_entity cannon = {0};

	cannon.type = ENEMY;
	cannon.position = game->boss.position;
	cannon.position.y += BOSS_HEIGHT / 2;
	cannon.direction.x = -1;
	entity_set_weapon(&cannon, '-', DEFAULT_BULLET_SPEED / MAX_FPS);
	game_shoot(game, cannon, set_enemy_bullet1);
}

void	boss_update(t_game *game)
{
	t_boss *boss = &game->boss;

	if (!boss->appeared && game->stat.n_kills >= KILLS_TO_SPAWN)
	{
		boss->position = (t_xy){GAME_WIDTH - BOSS_WIDTH - 2, (GAME_HEIGHT - BOSS_HEIGHT) / 2};
		boss->hp = BOSS_HP;
		boss->appeared = 1;
		game->board.entity_counter++;
	}
	/* 弾が進んだ先と、ボスが動いた先のどちらでも命中を取りこぼさない。 */
	boss_check_hits(game);
	if (boss->hp == 0 || game->status != RUNNING)
		return ;
	boss->ticks++;
	if (boss->ticks % DODGE_INTERVAL == 0)
	{
		dodge_incoming_shots(game);
		boss_check_hits(game);
	}
	if (boss->hp && game->status == RUNNING && boss->ticks % SHOT_INTERVAL == 0)
		fire_from_center(game);
}

void	boss_render(const t_boss *boss, WINDOW *win)
{
	static const char hull[BOSS_HEIGHT][BOSS_WIDTH + 1] = {"<###]", "[O##]", "<###]"};

	if (boss->hp == 0)
		return ;
	wattron(win, COLOR_PAIR(2) | A_BOLD);
	for (int row = 0; row < BOSS_HEIGHT; row++)
		mvwaddstr(win, boss->position.y + row, boss->position.x, hull[row]);
	wattroff(win, COLOR_PAIR(2) | A_BOLD);
}
