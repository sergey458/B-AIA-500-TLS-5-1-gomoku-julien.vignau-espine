/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#include "board.hpp"
#include <utility>

board::~board() {}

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

void board::board_resize(int size)
{
    _board.clear();
    _threat.clear();
    for (int i = 0; i < size; i++) {
        std::vector<std::pair<stone, std::vector<threat>>> tmp;
        for (int j = 0; j < size; j++) {
            tmp.push_back(std::make_pair(NONE, std::vector<threat>()));
        }
        _board.push_back(tmp);
    }
    _size = size;

}

position board::get_best_move(void) {
    int best_score = -1;
    position best_pos(-1, -1);
    //Iterate through the board and and add the value of all threat_value
    for (int i = 0; i < _size; i++) {
        for (int j = 0; j < _size; j++) {
            position pos(i, j);
            if (_board[i][j].first == NONE) {
                int score = 0;
                for (auto it = _board[i][j].second.begin(); it != _board[i][j].second.end(); it++) {
                    score += it->get_threat_level();
                }
                if (score > best_score) {
                    best_score = score;
                    best_pos = pos;
                }
                // std::cout << "DEBUG: pos: " << pos.x << "," << pos.y << " score: " << score << std::endl;
            }
        }
    }
    return best_pos;
}

void board::set_square(square_board square) {
    _board[square._pos.x][square._pos.y].first = square._stone;
    for (auto it = _board[square._pos.x][square._pos.y].second.begin(); it != _board[square._pos.x][square._pos.y].second.end(); it++) {
        int tmp = it->update_threat(&square);
        if (tmp == NO_LONGER_A_THREAT)
            it->kill_threat();
        else if (tmp == STILL_A_THREAT) 
            continue;
        else //(tmp == NOT_CONCERNED)
            continue; //Should remove the threat from the square but won't do it for optimization
    }
    find_threat(&square);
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

void board::remove_dead_threats(void) {
    for (auto it = _threat.begin(); it != _threat.end(); it++) {
        if (it->get_threat_level() == DEAD_THREAT) {
            _threat.erase(it);
        }
    }
}

void board::find_threat(square_board *last_move) {
    this->get_threat(last_move, position(0, -1), position(0, 1));
    this->get_threat(last_move, position(-1, 0), position(1, 0));
    this->get_threat(last_move, position(-1, -1), position(1, 1));
    this->get_threat(last_move, position(-1, 1), position(1, -1));
}

bool is_ok_stone(stone _stone, stone player_team) {
    if (_stone == player_team || _stone == NONE)
        return true;
    return false;
}

void board::get_threat(square_board *last_move, position vector_one, position vector_two) {
    // std::cout << "DEBUG: Getting threat" << std::endl;
    square_board line[9];
    for (int i = 1; i < 5; i++) {
        line[i - 1] = this->get_square((last_move->_pos + (vector_one * i)));
        line[4 + i] = this->get_square((last_move->_pos + (vector_two * i)));
    }
    line[4] = this->get_square(last_move->_pos);
    for (int i = 0; i < 5; i++) {
        // std::cout << "DEBUG: " << line[i]._stone << " " << line[i + 1]._stone << " " << line[i + 2]._stone << " " << line[i + 3]._stone << " " << line[i + 4]._stone << std::endl;
        if (is_ok_stone(line[i]._stone, last_move->_stone) && is_ok_stone(line[i + 1]._stone, last_move->_stone) && is_ok_stone(line[i + 2]._stone, last_move->_stone) && is_ok_stone(line[i + 3]._stone, last_move->_stone) && is_ok_stone(line[i + 4]._stone, last_move->_stone)) {
            if (line[i]._stone == last_move->_stone || line[i]._stone == NONE) {
                this->create_threat(&line[i], &line[i + 1], &line[i + 2], &line[i + 3], &line[i + 4], last_move->_stone);
            }
        }
    }
}

void board::create_threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
{
    // std::cout << "DEBUG: Creating threat" << std::endl;
    threat new_threat(a, b, c, d, e, player_team);
    for (auto it = this->_threat.begin(); it != this->_threat.end(); it++) {
        if (new_threat == *it)
            return;
    }
    this->_threat.push_back(new_threat);
    this->_board[a->_pos.x][a->_pos.y].second.push_back(new_threat);
    this->_board[b->_pos.x][b->_pos.y].second.push_back(new_threat);
    this->_board[c->_pos.x][c->_pos.y].second.push_back(new_threat);
    this->_board[d->_pos.x][d->_pos.y].second.push_back(new_threat);
    this->_board[e->_pos.x][e->_pos.y].second.push_back(new_threat);
}
