#include "ft_shmup.h"

void	set_background(t_entity *slot)
{
	double	random = randfloat(0, 1);
	slot->type = BACKGROUND;
	if (random < 0.3)
	{
		slot->sprite = 'o';
		slot->speed = 200 / MAX_FPS;
	}
	else if (random < 0.7)
	{
		slot->sprite = '*';
		slot->speed = 300 / MAX_FPS;
	}
	else	
	{
		slot->sprite = '.';
		slot->speed = 100 / MAX_FPS;
	}
	slot->position = (t_xy){ 
		.x = GAME_WIDTH-2, 
		.y = randint(1, GAME_HEIGHT - 1) 
	};
	slot->direction = (t_xy){ 
		.x = -1, 
		.y = 0 
	};
	slot->weapon = (t_weapon){0};
	slot->active = 1;
}

void	set_background_randpos(t_entity *slot)
{
	double	random = randfloat(0, 1);
	slot->type = BACKGROUND;
	if (random < 0.3)
	{
		slot->sprite = 'o';
		slot->speed = 300 / MAX_FPS;
	}
	else if (random < 0.7)
	{
		slot->sprite = '*';
		slot->speed = 400 / MAX_FPS;
	}
	else	
	{
		slot->sprite = '.';
		slot->speed = 500 / MAX_FPS;
	}
	slot->position = (t_xy){
		.x = randint(1, GAME_WIDTH - 1),
		.y = randint(1, GAME_HEIGHT - 1)
	};
	slot->direction = (t_xy){ 
		.x = -1, 
		.y = 0 
	};
	slot->weapon = (t_weapon){0};
	slot->active = 1;
}

void    set_bullet1(t_entity shooter, t_entity *bullet)
{
    if (shooter.type == PLAYER)
    {
        bullet->type = PLAYER_LASER;
        bullet->direction.x = 1;
        bullet->direction.y = 0;
    }
    else
    {
        bullet->type = ENEMY_LASER;
        bullet->direction.x = shooter.direction.x;
        bullet->direction.y = shooter.direction.y;
    }
    bullet->sprite = shooter.weapon.sprite;
    bullet->weapon = (t_weapon){0};
    bullet->sprite = shooter.weapon.sprite;
    bullet->speed = shooter.weapon.speed;
    bullet->position.x = shooter.position.x + shooter.direction.x;
    bullet->position.y = shooter.position.y + shooter.direction.y;
    bullet->active = 1;
}

void		set_enemy_bullet1(t_entity shooter, t_entity *bullet)
{
	bullet->type = ENEMY_LASER;
	bullet->direction.x = shooter.direction.x;
	bullet->direction.y = shooter.direction.y;
    bullet->sprite = shooter.weapon.sprite;
    bullet->weapon = (t_weapon){0};
    bullet->sprite = shooter.weapon.sprite;
    bullet->speed = shooter.weapon.speed;
    bullet->position.x = shooter.position.x + shooter.direction.x;
    bullet->position.y = shooter.position.y + shooter.direction.y;
    bullet->active = 1;

}

void	set_player1(t_entity *player)
{
	player->type = PLAYER;
	player->sprite = '}';
	player->position = (t_xy){ 
		.x = GAME_WIDTH / 4,
		.y = GAME_HEIGHT / 2
	};
	player->direction = (t_xy){0};
	player->speed = 0;
	player->active = 1;
	entity_set_weapon(player, '=', 160 / MAX_FPS);
}

void	set_enemy_badguy1(t_entity *enemy)
{
	int	speed = randint(-10, 10) + DEFAULT_ENEMY_SPEED;

	enemy->type = ENEMY;
	enemy->sprite = 'X';
	enemy->position = (t_xy){ 
		.x = GAME_WIDTH-1, 
		.y = randint(1, GAME_HEIGHT - 1) 
	};
	enemy->direction = (t_xy){
		.x = -1, 
		.y = 0 
	};
	enemy->speed = speed / MAX_FPS;
	enemy->active = 1;
	entity_set_weapon(enemy, '-', (speed - randint(50, 100)) / MAX_FPS);
}


int	entity_check_collision(t_entity entity, t_entity other)
{
	if (entity.active && other.active)
		if (entity.position.x == other.position.x)
			if (entity.position.y == other.position.y)
				return (1);
	return (0);
}

void	entity_set_weapon(t_entity *entity, char sprite, int speed)
{
	entity->weapon.sprite = sprite;
	entity->weapon.speed = speed;
	entity->weapon.active = 1;
	entity->weapon.shooting_rate = DEFAULT_SHOOTING_RATE / MAX_FPS;
}

/**
	* @brief makes passed entity advance according to its direction.
*/
int	entity_advance(t_entity *entity)
{
	entity->position.y += entity->direction.y;
	entity->position.x += entity->direction.x;
	return (1);
}

/**
 * @brief for each row, choose at random wether to spawn an enemy.
 */
void	generate_wave(t_game *game)
{
	for (int i = 0; i < 8; ++i)
	{
		if (randint(0, 100) < 50)
			game_add_enemy(game);
	}
}
