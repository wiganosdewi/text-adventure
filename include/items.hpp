#pragma once

#include "entity.hpp"

#include <memory>
#include <string>

enum ItemType {
    BASEITEM,
    WEAPON,
    POTION,
    HELMET,
    CHESTPLATE,
    LEGGINGS,
    BOOTS,
};

class Item {
public:
    std::string name;

    Item(std::string name, ItemType item_type);
    virtual ~Item() = default;

    ItemType type();

private:
    const ItemType item_type;
};


enum DamageType {
    BLUNT,
    POINTY,
    SHARP,
};

class Weapon : public Item {
public:
    float damage;

    Weapon(std::string name, float damage);
};


enum PotionEffect {
    HEALTH,
    STRENGTH,
    VENOM,
};

class Potion : public Item {
public:
    PotionEffect effect;
    float value;

    Potion(std::string name, PotionEffect effect, float value);

    void deal_effect(std::shared_ptr<Entity> entity);
};


class Helmet : public Item {
public:
    float armor_value;

    Helmet(std::string name, float armor_value);
};


class ChestPlate: public Item {
public:
    float armor_value;

    ChestPlate(std::string name, float armor_value);
};


class Leggings : public Item {
public:
    float armor_value;

    Leggings(std::string name, float armor_value);
};


class Boots : public Item {
public:
    float armor_value;

    Boots(std::string name, float armor_value);
};