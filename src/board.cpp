/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#include "../board.hpp"

board::board(int size) {
    for (int i = 0; i < size; i++) {
        std::vector<stone> tmp;
        for (int j = 0; j < size; j++) {
            tmp.push_back(NONE);
        }
        _board.push_back(tmp);
    }
    _size = size;
}

void board::set_board(std::vector<square_board> *stones) {
    for (auto it = stones->begin(); it != stones->end(); it++) {
        _board[it->_pos.x][it->_pos.y] = it->_stone;
    }
}

void board::restart(void) {
    for (auto it = _board.begin(); it != _board.end(); it++) {
        for (auto it2 = it->begin(); it2 != it->end(); it2++) {
            *it2 = NONE;
        }
    }
}

void board::set_square(square_board square) {
    _board[square._pos.x][square._pos.y] = square._stone;
}

int board::get_size(void) {
    return _size;
}
