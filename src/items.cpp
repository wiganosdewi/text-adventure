#include "items.hpp"

Item::Item(std::string name, ItemType item_type): name(name), item_type(item_type) {}

ItemType Item::type() {
    return item_type;
}


Weapon::Weapon(std::string name, float damage): Item(name, WEAPON), damage(damage) {}


Potion::Potion(std::string name, PotionEffect effect, float value): Item(name, POTION), effect(effect), value(value) {}

void Potion::deal_effect(std::shared_ptr<Entity> entity) {
    switch (effect) {
        case HEALTH:
            entity->heal(value);
            break;

        case STRENGTH:
            // Strength case
            break;
        
        case VENOM:
            // Venom case
            break;
    }
}


Helmet::Helmet(std::string name, float armor_value): Item(name, HELMET), armor_value(armor_value) {}


ChestPlate::ChestPlate(std::string name, float armor_value): Item(name, CHESTPLATE), armor_value(armor_value) {}


Leggings::Leggings(std::string name, float armor_value): Item(name, LEGGINGS), armor_value(armor_value) {}


Boots::Boots(std::string name, float armor_value): Item(name, BOOTS), armor_value(armor_value) {}
