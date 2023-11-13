/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#include "../board.hpp"
#include <utility>

board::board(int size) {
    for (int i = 0; i < size; i++) {
        std::vector<std::pair<stone, std::vector<threat>>> tmp;
        for (int j = 0; j < size; j++) {
            tmp.push_back(std::make_pair(NONE, std::vector<threat>()));
        }
        _board.push_back(tmp);
    }
    _size = size;
}

void board::set_board(std::vector<square_board> *stones) {
    for (auto it = stones->begin(); it != stones->end(); it++) {
        _board[it->_pos.x][it->_pos.y].first = it->_stone;
    }
}

void board::restart(void) { //Might not be working anymore
    for (auto it = _board.begin(); it != _board.end(); it++) {
        for (auto it2 = it->begin(); it2 != it->end(); it2++) {
            it2->first = NONE;
        }
    }
}

void board::set_square(square_board square) {
    _board[square._pos.x][square._pos.y].first = square._stone;
}

int board::get_size(void) {
    return _size;
}

stone board::get_stone(position pos) {
    if (pos.x < 0 || pos.x >= _size || pos.y < 0 || pos.y >= _size)
        return OUT_OF_BOUND;
    return _board[pos.x][pos.y].first;
}

square_board board::get_square(position pos) {
    if (pos.x < 0 || pos.x >= _size || pos.y < 0 || pos.y >= _size)
        return square_board(pos.x, pos.y, OUT_OF_BOUND);
    return square_board(pos.x, pos.y, this->get_stone(pos));
}

void board::update_threat(square_board *last_move)
{
    for (auto it = this->_threat.rbegin(); it != this->_threat.rend(); ++it) {
        if (it->update_threat(last_move) == NO_LONGER_A_THREAT) {
            auto index = std::distance(this->_threat.begin(), it.base() - 1);
            this->_threat.erase(this->_threat.begin() + index);
        }
    }
}

//TODO: verify if the get_threat function call are with the correct position
void board::find_threat(square_board *last_move) {
    this->get_threat(last_move, position(0, -1), position(0, 1));
    this->get_threat(last_move, position(-1, 0), position(1, 0));
    this->get_threat(last_move, position(-1, -1), position(1, 1));
    this->get_threat(last_move, position(-1, 1), position(1, -1));
}

void board::get_threat(square_board *last_move, position vector_one, position vector_two) {
    square_board line[9];
    for (int i = 1; i < 5; i++) {
        line[i - 1] = this->get_square((last_move->_pos + (vector_one * i)));
        line[4 + i] = this->get_square((last_move->_pos + (vector_two * i)));
    }
    line[4] = this->get_square(last_move->_pos);
    // If 5 in a row are == to last_move->_stone or NONE, create a threat using create_threat
    for (int i = 0; i < 5; i++) {
        if (line[i]._stone == line[i + 1]._stone && line[i + 1]._stone == line[i + 2]._stone && line[i + 2]._stone == line[i + 3]._stone && line[i + 3]._stone == line[i + 4]._stone) {
            if (line[i]._stone == last_move->_stone || line[i]._stone == NONE) {
                this->create_threat(&line[i], &line[i + 1], &line[i + 2], &line[i + 3], &line[i + 4], last_move->_stone);
            }
        }
    }
}

void board::create_threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
{
    threat new_threat(a, b, c, d, e, player_team);
    for (auto it = this->_threat.begin(); it != this->_threat.end(); it++) {
        if (new_threat == *it)
            return;
    }
    this->_threat.push_back(new_threat);
}
