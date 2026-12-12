#include "entity.hpp"

#include <iostream>

Entity::Entity(): base_health(0), base_damage(0) {
    health = base_health;
    name = "entity";
}

Entity::Entity(float e_health, float e_damage): base_health(e_health), base_damage(e_damage) {
    health = base_health;
    name = "entity";
}

// Returns true if damage taken is fatal
bool Entity::take_damage(float damage_taken) {
    if (damage_taken > 0) {
        health -= damage_taken;
        if (health <= 0) {
            return true;
        }
    }
    return false;
}

void Entity::heal(float value) {
    float health_value = health + value;
    if (health + value >= base_health) {
        health = base_health;
    }
    else {
        health = health_value;
    }
    std::cout << name << " healed for " << value - (health_value - base_health) << " health\n";
}