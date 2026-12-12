#include "string.hpp"

#include <iostream>
#include <string>
#include <sstream>
#include <vector>


std::vector<std::string> break_tokens(std::string text) {
    std::vector<std::string> tokens;
    std::istringstream iss(text);

    std::string token;
    while (iss >> token) {
        tokens.emplace_back(token);
    }

    return tokens;
}

// std::vector<std::string> find_tokens(std::vector<std::string> tokens_vec) {

// }

std::string remove_special_chars(std::string text) {
    const int SIZE = 4;
    const char special_chars[SIZE] = {'!', '?', ',', '.'};

    for (int i = 0; i < SIZE; i++) {
        int index = text.find(special_chars[i]);

        while (index != std::string::npos) {
            text.erase(index, 1);
            index = text.find(special_chars[i]);
        }
    }

    return text;
}