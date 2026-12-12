#pragma once

#include <string>
#include <vector>

class Entity {
public:
    std::string name;

    float base_health;
    float base_damage;

    float health;

    Entity();
    Entity(float e_health, float e_damage);

    bool take_damage(float damage_taken);

    void heal(float value);
};
