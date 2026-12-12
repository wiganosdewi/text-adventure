#include "enemy.hpp"

#include "player.hpp"

#include <iostream>


Enemy::Enemy(float e_health, float e_damage): Entity(e_health, e_damage) {
    name = "enemy";
    health = base_health;
}

// returns true if damage taken was lethal
bool Enemy::take_damage(float damage_taken) {
    if (damage_taken > 0) {
        bool is_dead = Entity::take_damage(damage_taken);
        std::cout << "\nenemy has taken " << damage_taken << " damage. They have " << health << " health left.\n\n";
        return is_dead;
    }
    return false;
}

bool Enemy::attack(Player* player) {
    std::cout << "enemy attacks you for " << base_damage << " damage!\n\n";
    return player->take_damage(base_damage);
}