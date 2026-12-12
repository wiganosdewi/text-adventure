#include "Game.hpp"

#include "string.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>


Game::Game(): curr_room(&map["0;0"]) {
    player = Player(10, 2);

    std::cout << "You wake up in a room from a house that you have never seen before.\n"
        "You don't remember much, but you know that you must leave this place\n"
        "What do you do? (type \"/help\" for guide)\n";
    
    map["0;0"].enemies.emplace_back(Enemy(10.0, 2.0));
    map["0;0"].enemies.emplace_back(Enemy(10.0, 2.0));

    // player.inventory.emplace_back(std::make_shared<Item>(Helmet("Bronze helm", 2)));
    // player.equip(player.inventory[1]);
}

void Game::update() {
    std::string action;
    std::getline(std::cin, action);
    action = remove_special_chars(action);

    tokens_vec = break_tokens(action);

    find_tokens();

    if (curr_action != EMPTY_ACTION) {
        std::cout << "action: " << curr_action << "\n";
    }
    successful_action = determine_action();
    if (curr_room->enemies.size() >= 1 && successful_action) {
        for (int i = 0; i < curr_room->enemies.size(); i++) {
            std::cout << "enemy " << i + 1 << ":\n";
            curr_room->enemies[i].attack(&player);
        }
    }
}

void Game::output_state() {
    if (successful_action) {
        std::cout << "What do you do?\n";
    }
}

// returns true if action was successful 
bool Game::determine_action() {
    switch(curr_action) {
        case EMPTY_ACTION:
            std::cout << "Missing action in command. Type \"/help\" for a guide on how to use actions.\n";
            break;
        
        case ATTACK:
            switch (curr_subject) {
                case EMPTY_NOUN:
                    std::cout << "Missing subject in command. To attack type \"attack enemy\".\n";
                    break;
                
                case ENEMY:
                    return handle_attack();
                    break;
                
                case PLAYER:
                    std::cout << "Not sure if I should make it possible to attack yourself. "
                        "Change this dialog option in the future\n";
                    break;
                
                case ITEM:
                    std::cout << "Cannot attack item. If you wish to use a certain item, "
                        "type \"use item\" to open menu for specific items\n";
                    break;
            }
        
        case EQUIP:
            switch (curr_subject) {
                case ITEM:
                    // Go through
                    break;
                
                case EMPTY_NOUN:
                    // Go through as well
                    break;
                
                default:
                    // Stop equip actions with weird subjects
                    std::cout << "To use equip action, type in \"equip item\" or just \"equip\"";
                    return false;
            }
            // continue with code for equip
            
            int item_counter = 0;
            for (auto& item : player.inventory) {
                if (item->type() == HELMET || item->type() == CHESTPLATE || item->type() == LEGGINGS || item->type() == BOOTS) {
                    std::cout << "Item " << item_counter + 1 << ": " << item->name << " - " << item->armor_value << " defense\n";
                }
                item_counter += 1;
            }

            std::string user_input;
            std::getline(std::cin, user_input);
    }
    return false;
}

// Returns true if there is enemies to attack
bool Game::handle_attack() {
    std::vector<Enemy>& enemies_vec = curr_room->enemies;
    int enemy_count = enemies_vec.size();
    if (enemy_count == 0) {
        std::cout << "There are no enemies in this room, you may proceed freely\n";
        return false;
    }
    else if (enemy_count > 1) {
        std::cout << "Which enemy do you choose to attack?\n\n";
        for (int i = 0; i < enemy_count; i++) {
            std::cout << "enemy " << i + 1 << 
                ":\n - health: " << enemies_vec[i].health << 
                "\n - damage: " << enemies_vec[i].base_damage << "\n\n";
        }

        int enemy_number;
        while (true) {
            std::string user_input;
            std::getline(std::cin, user_input);
            try {
                enemy_number = std::stoi(user_input);
            }
            catch (std::invalid_argument) {
                std::cout << "type in a number\n";
                continue;
            }
            if (enemy_number - 1 < 0 || enemy_number - 1 >= enemy_count) {
                std::cout << "number out of range. Type in a number between 1 and " << enemy_count << "\n";
                continue;
            }
            break;
        }
        if (player.attack(&(enemies_vec[enemy_number - 1]))) {
            enemies_vec.erase(enemies_vec.begin() + (enemy_number - 1));
        }
    }
    else {
        if (player.attack(&(curr_room->enemies[0]))) {
            enemies_vec.erase(enemies_vec.begin());
        }
    }
    return true;
}

bool Game::handle_equip() {
    // Implement function
    return false;
}

void Game::find_tokens() {
    curr_action = EMPTY_ACTION;
    for (auto& token : tokens_vec) {
        for (auto& token_char : token) {
            token_char = tolower(token_char);
        }
        if (verbs.find(token) != verbs.end()) {
            curr_action = verbs.at(token);
        }
    }

    curr_subject = EMPTY_NOUN;
    for (auto& token : tokens_vec) {
        for (auto& token_char : token) {
            token_char = tolower(token_char);
        }

        if (nouns.find(token) != nouns.end()) {
            curr_subject = nouns.at(token);
        }
    }
}