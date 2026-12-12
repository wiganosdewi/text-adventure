#include "player.hpp"

#include "enemy.hpp"
#include "items.hpp"

#include <iostream>

Player::Player(): Entity() {}

Player::Player(float p_health, float p_damage): Entity(p_health, p_damage) {
    name = "player";

    inventory.emplace_back(std::make_shared<Weapon>("sword", 2));
    weapon = std::dynamic_pointer_cast<Weapon>(inventory[0]);
    std::cout << "The weapon that player is holding is a " << inventory[0]->name << " that deals " << weapon->damage << " damage\n";
}

// return true if damage dealt was lethal
bool Player::attack(Enemy* enemy_attacked) {
    float damage;
    if (weapon) {
        damage = weapon->damage + base_damage;
    }
    else {
        damage = base_damage;
    }
    return enemy_attacked->take_damage(damage);
}

void Player::equip(std::shared_ptr<Item> item) {
    switch (item->type()) {
        case HELMET:
            armor.helmet = std::dynamic_pointer_cast<Helmet>(item);
            std::cout << "armor is a helmet\n";
            break;
        
        case CHESTPLATE:
            armor.chest_plate = std::dynamic_pointer_cast<ChestPlate>(item);
            std::cout << "armor is a chestplate\n";
            break;
        
        case LEGGINGS:
            armor.leggings = std::dynamic_pointer_cast<Leggings>(item);
            std::cout << "armor is leggings\n";
            break;

        case BOOTS:
            armor.boots = std::dynamic_pointer_cast<Boots>(item);
            std::cout << "armor is boots\n";
            break;
            
        default:
            std::cout << "This item is not a piece of armor and cannot be equipped\n";
            break;
    }
}