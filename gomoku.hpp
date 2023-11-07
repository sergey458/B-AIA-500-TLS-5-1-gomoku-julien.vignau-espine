/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** gomoku
*/

#ifndef GOMOKU_HPP_
#define GOMOKU_HPP_

#include <utility>
#include <string>

enum game_type {
    HUMAN = 0,
    BRAIN = 1,
    TOURNAMENT = 2,
    NETWORK_TOURNAMENT = 3
};

enum rule {
    FIVE_IN_ROW = 1,
    CONTINUOUS_GAME = 2,
    RENJU = 4,
    CARO = 8
};

struct info {
    float timeout_turn;
    float timeout_match;
    int max_memory;
    float time_left;
    game_type _game_type;
    rule _rule;
    std::pair<int, int> evaluate;
    std::string folder;
};

class gomoku {
    private:

    public:
};

#endif /* !GOMOKU_HPP_ */
