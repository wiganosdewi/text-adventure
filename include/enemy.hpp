#pragma once

#include "entity.hpp"

class Player;

class Enemy : public Entity {
public:

    Enemy(float e_health, float e_damage);

    bool take_damage(float damage_taken);

    bool attack(Player* player);
};