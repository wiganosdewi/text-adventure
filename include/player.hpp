#pragma once

#include "entity.hpp"
#include "items.hpp"

#include <memory>
#include <vector>

class Enemy;

struct Armor {
    std::shared_ptr<Helmet> helmet;
    std::shared_ptr<ChestPlate> chest_plate;
    std::shared_ptr<Leggings> leggings;
    std::shared_ptr<Boots> boots;
};

class Player : public Entity {
public:
    std::shared_ptr<Weapon> weapon;

    Armor armor;

    std::vector<std::shared_ptr<Item>> inventory;

    Player();
    Player(float p_health, float p_damage);

    void equip(std::shared_ptr<Item> item);

    bool attack(Enemy* enemy_attacked);
};