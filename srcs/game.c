#include "ft_shmup.h"

/* HP が 0 のときは減らさず、0 になった時点でゲームオーバーにする。 */
static void	_damage_player(t_game *game)
{
	if (game->stat.hp > 0)
	{
		game->stat.hp = game->stat.hp - 1;
	}
	if (game->stat.hp == 0)
	{
		game->status = OVER;
	}
}

static t_entity	*_find_available_slot(t_entity *array, size_t size)
{
	size_t	i;

	i = -1;
	while (++i < size)
	{
		if (array[i].active == 0)
			return (&array[i]);
	}
	return (NULL);
}

static int	_game_add_background(t_game *game, void (f)(t_entity*))
{
	t_entity	*new;
	t_entity	*background;

	background = game->board.background;
	new = _find_available_slot(background, BACKGROUND_ARRAY_SIZE);
	if (new)
	{
		f(new);
		game->board.entity_counter++;
	}
	return (0);
}

static void	_enemy_shoot(t_game *game, t_entity *enemy)
{
	if (enemy->active == 0)
		return ;
	if (enemy->weapon.shooting_rate == 0)
		return ;
	if (game->frame_counter % enemy->weapon.shooting_rate == 0)
		if (randint(0, 100) < 5)
			game_shoot(game, *enemy, set_enemy_bullet1);
}

static void	_game_destroy_entity(t_game *game, t_entity *entity)
{
	if (entity->active)
	{
		entity->active = 0;
		game->board.entity_counter--;
	}
}

/*
 * 前の更新で重なった敵と弾を、弾が動いて離れる前に処理する。
 * 移動した後の当たり判定は、game_update の既存の処理で続ける。
 */
static void	_resolve_existing_hits(t_game *game)
{
	t_entity	*enemy;
	t_entity	*bullet;

	for (int enemy_index = 0; enemy_index < ENEMIES_ARRAY_SIZE;
		enemy_index++)
	{
		/* enemy は、今回調べる敵または敵弾を指す。 */
		enemy = &game->board.enemies[enemy_index];
		/* 自機にも重なっている場合は、後の処理で自機への命中を優先する。 */
		if (entity_check_collision(game->player, *enemy))
		{
			continue ;
		}
		for (int bullet_index = 0; bullet_index < FRIENDS_ARRAY_SIZE;
			bullet_index++)
		{
			bullet = &game->board.friends[bullet_index];
			if (entity_check_collision(*enemy, *bullet))
			{
				/* 敵弾を消した場合は、敵の撃破数には加えない。 */
				if (enemy->type == ENEMY)
				{
					game->stat.n_kills++;
				}
				_game_destroy_entity(game, enemy);
				_game_destroy_entity(game, bullet);
				/* この敵の処理は終わったので、次の敵へ進む。 */
				break ;
			}
		}
	}
}

void	game_init(t_game *game)
{
	game->status = RUNNING;
	game->last_frame_time = time_in_us();
	game->stat = (t_game_stat){
		.hp = BASE_HP,
		.n_kills = 0,
		.start_time = time_in_milliseconds()
	};
	game->board = (t_board){0};
	game->boss = (t_boss){0};
	game->fps_start_time = time_in_milliseconds();
	game->fps = 0.;
	game->frame_counter = 0;
	set_player1(&game->player);
	for (int i = 0; i < BACKGROUND_ARRAY_SIZE; i++)
	{
		if (randfloat(0, 1) < 0.102)
			_game_add_background(game, set_background_randpos);
	}

}

int	game_shoot(t_game *game, t_entity shooter, void (*set_bullet)(t_entity shooter, t_entity *bullet))
{
	t_entity	*slot;

	if (shooter.type == ENEMY)
		slot = _find_available_slot(game->board.enemies, ENEMIES_ARRAY_SIZE);
	else
		slot = _find_available_slot(game->board.friends, FRIENDS_ARRAY_SIZE);
	if (slot)
	{
		set_bullet(shooter, slot);
		game->board.entity_counter++;
		return (1);
	}
	return (0);
}

int	game_add_enemy(t_game *game)
{
	t_entity	*new;
	t_entity	*enemies;

	enemies = game->board.enemies;
	new = _find_available_slot(enemies, ENEMIES_ARRAY_SIZE);
	if (new)
	{
		set_enemy_badguy1(new);
		game->board.entity_counter++;
	}
	return (0);
}

void	game_update_player_position(t_game *game, int x, int y)
{
	t_entity player;

	player = game->player;
	if (player.position.x + x < 1 || player.position.x + x > GAME_WIDTH - 2)
		return ;
	if (player.position.y + y < 1 || player.position.y + y > GAME_HEIGHT- 2)
		return ;
	game->player.position.x += x;
	game->player.position.y += y;
	boss_check_hits(game);
	if (game->status == OVER)
		return ;
	for (int i = 0; i < ENEMIES_ARRAY_SIZE; i++)
	{
		if (entity_check_collision(game->player, game->board.enemies[i]))
		{
			if (game->board.enemies[i].type == ENEMY)
			{
				game->stat.hp = 0;
				game->status = OVER;
			}
			if (game->board.enemies[i].type == ENEMY_LASER)
			{
				_damage_player(game);
			}
			_game_destroy_entity(game, &game->board.enemies[i]);
		}
	}
}

int	is_out_of_box(t_entity *entity)
{
	if (entity->position.x >= 1 && entity->position.x <= GAME_WIDTH - 2)
		return (entity->position.y <= 0 || entity->position.y > GAME_HEIGHT - 1);
	return (TRUE);
}

/**
	* @brief updates the position of every game entity except player,
	* @brief then renders the game on screen.
	* @brief also generates a wave every X frames,
	* @brief and makes every enemy shoot every Y frames
*/
void	game_update(t_game *game)
{
	t_entity	*enemies;
	t_entity	*friends;
	t_entity	*background;

	if (game->status == OVER)
		return ;
	enemies = game->board.enemies;
	friends = game->board.friends;
	background = game->board.background;
	if (game->stat.hp == 0)
	{
		game->status = OVER;
		return ;
	}
	if (game->frame_counter % (TIME_BETWEEN_WAVES / MAX_FPS) == 0 && randint(0, 100) < 7)
		game_add_enemy(game);

	_resolve_existing_hits(game);
	boss_check_hits(game);
	if (game->status == OVER)
		return ;

	// FOR EACH FRIEND
	for (int i = 0; i < FRIENDS_ARRAY_SIZE; i++)
	{
		if (friends[i].active == 0)
			continue ;
		else if (friends[i].speed == 0)
			continue ;
		if (game->frame_counter % friends[i].speed == 0)
			entity_advance(&friends[i]);
		if (is_out_of_box(&friends[i]))
			_game_destroy_entity(game, &friends[i]);
	}

	for (int i = 0; i < BACKGROUND_ARRAY_SIZE; i++)
	{
		if (randfloat(0, 1) < 0.002)
			_game_add_background(game, set_background);
		if (background[i].active == 0)
			continue ;
		else if (background[i].speed == 0)
			continue ;
		if (game->frame_counter % background[i].speed == 0)
			entity_advance(&background[i]);
		if (is_out_of_box(&background[i]))
			_game_destroy_entity(game, &background[i]);
	}

	// FOR EACH ENEMY
	// every friendly entity just advanced.
	// Check for collisions with updated friends and then advance.
	for (int i = 0; i < ENEMIES_ARRAY_SIZE; i++)
	{
		if (enemies[i].active == 0)
			continue ;
		else if (enemies[i].speed == 0)
			continue ;
		// check collision between player and the entity
		if (entity_check_collision(game->player, enemies[i]))
		{
			if (enemies[i].type == ENEMY)
			{
				game->stat.hp = 0;
				game->status = OVER;
				return ;
			}
			else
			{
				_game_destroy_entity(game, &game->board.enemies[i]);
				_damage_player(game);
			}
		}
		else
		{
			// check collision between any friend and the entity
			for (int j = 0; j < FRIENDS_ARRAY_SIZE; j++)
			{
				if (entity_check_collision(enemies[i], friends[j]))
				{
					if (enemies[i].type == ENEMY)
						game->stat.n_kills++;
					_game_destroy_entity(game, &enemies[i]);
					_game_destroy_entity(game, &friends[j]);
					break ;
				}
			}
		}
		if (!enemies[i].active)
			continue ;
		if (game->frame_counter % enemies[i].speed == 0)
		{
			entity_advance(&enemies[i]);
			if (enemies[i].type == ENEMY
				&& entity_check_collision(game->player, enemies[i]))
			{
				game->stat.hp = 0;
				game->status = OVER;
				return ;
			}
			if (is_out_of_box(&enemies[i]))
			{
				if (enemies[i].type == ENEMY)
				{
					_damage_player(game);
				}
				_game_destroy_entity(game, &enemies[i]);
			}
		}
		// shoot probability for enemy
		if (enemies[i].type == ENEMY)
			_enemy_shoot(game, &enemies[i]);
	}
	if (game->status == RUNNING)
		boss_update(game);
	long long dif = (1000000 * 1. / (MAX_FPS)) - (time_in_us() - game->last_frame_time);
	if (dif >= 0)
		usleep(dif);
	game->last_frame_time = time_in_us();
	++game->frame_counter;
}
