#pragma once

#include "enemy.hpp"
#include "player.hpp"

#include <string>
#include <unordered_map>
#include <vector>

struct room {
    std::vector<Item> items;
    std::vector<Enemy> enemies;
};

enum action {
    EMPTY_ACTION,
    ATTACK,
    EQUIP,
    LOOK,
    USE,
    WALK,
};

enum noun {
    EMPTY_NOUN,
    ENEMY,
    ITEM,
    PLAYER,
};

class Game {
public:
    std::vector<std::string> tokens_vec;

    std::unordered_map<std::string, room> map;

    Player player;

    bool successful_action;

    enum action curr_action = EMPTY_ACTION;
    enum noun curr_subject = EMPTY_NOUN;

    room* curr_room;

    Game();

    void update();
    void output_state();

    bool determine_action();
    bool handle_attack();
    bool handle_equip();

    void generate_map();

    void find_tokens();

private:
    const std::unordered_map<std::string, action> verbs = {
        {"attack", ATTACK}, 
        {"kill", ATTACK}, 
        {"hit", ATTACK},

        {"equip", EQUIP},
    
        {"look", LOOK},
        {"examine", LOOK},
        {"observe", LOOK},

        {"use", USE},
    
        {"walk", WALK},
        {"go", WALK},
        {"enter", WALK},
        {"sneak", WALK},
    };

    const std::unordered_map<std::string, noun> nouns = {
        {"enemy", ENEMY},
    
        {"me", PLAYER},
        {"myself", PLAYER},
        {"player", PLAYER},

        {"item", ITEM},
    };
};