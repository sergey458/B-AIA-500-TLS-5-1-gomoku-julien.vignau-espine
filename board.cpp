/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#include "board.hpp"
#include "threat.hpp"
#include "useful.hpp"
#include <utility>

board::~board() {}

board::board(int size) {
    for (int i = 0; i < size; i++) {
        std::vector<std::pair<stone, std::vector<std::shared_ptr<threat>>>> tmp;
        for (int j = 0; j < size; j++) {
            tmp.push_back(std::make_pair(NONE, std::vector<std::shared_ptr<threat>>()));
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

void board::restart(void) { //TODO: Check if it works //Should be working
    this->_threat.clear();
    for (auto it = _board.begin(); it != _board.end(); it++) {
        for (auto it2 = it->begin(); it2 != it->end(); it2++) {
            it2->first = NONE;
            it2->second.clear();
        }
    }
}

void board::board_resize(int size)
{
    _board.clear();
    _threat.clear();
    for (int i = 0; i < size; i++) {
        std::vector<std::pair<stone, std::vector<std::shared_ptr<threat>>>> tmp;
        for (int j = 0; j < size; j++) {
            tmp.push_back(std::make_pair(NONE, std::vector<std::shared_ptr<threat>>()));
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
                score = evaluate_threat(&_board[i][j].second);
                if (score >= best_score) {
                    best_score = score;
                    best_pos = pos;
                }
                // std::cout << "DEBUG pos: " << pos.x << "," << pos.y << " score: " << score << std::endl;
            }
        }
    }
    // std::cout << "DEBUG best pos: " << best_pos.x << "," << best_pos.y << " score: " << best_score << std::endl;
    return best_pos;
}

void board::set_square(square_board square) {
    _board[square._pos.x][square._pos.y].first = square._stone;
    for (auto it = _board[square._pos.x][square._pos.y].second.begin(); it != _board[square._pos.x][square._pos.y].second.end(); it++) {
        it->get()->update_threat(&square);
    }
    this->remove_dead_threats();
    this->find_threat(&square);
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

// void board::remove_dead_threats(void) {
//     for (auto it = _threat.begin(); it != _threat.end(); it++) {
//         if (it->get()->get_threat_level() == DEAD_THREAT) {
//             _threat.erase(it);
//         }
//     }
// }
#include <algorithm>
void board::remove_dead_threats(void) {
    // Use erase-remove idiom to remove dead threats
    _threat.erase(
        std::remove_if(_threat.begin(), _threat.end(),
            [](const auto& threat) {
                return threat->get_threat_level() == DEAD_THREAT;
            }),
        _threat.end()
    );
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
    // std::cout << "DEBUG Getting threat" << std::endl;
    square_board line[9];
    for (int i = 0; i < 5; i++) {
        line[i] = this->get_square((last_move->_pos + (vector_one * (4 - i))));
        line[4 + i] = this->get_square((last_move->_pos + (vector_two * i)));
    }
    line[4] = this->get_square(last_move->_pos);
    for (int i = 0; i < 5; i++) {
        // std::cout << "DEBUG " << line[i]._stone << " " << line[i + 1]._stone << " " << line[i + 2]._stone << " " << line[i + 3]._stone << " " << line[i + 4]._stone << std::endl;
        if (is_ok_stone(line[i]._stone, last_move->_stone) && is_ok_stone(line[i + 1]._stone, last_move->_stone) && is_ok_stone(line[i + 2]._stone, last_move->_stone) && is_ok_stone(line[i + 3]._stone, last_move->_stone) && is_ok_stone(line[i + 4]._stone, last_move->_stone)) {
            this->create_threat(&line[i], &line[i + 1], &line[i + 2], &line[i + 3], &line[i + 4], last_move->_stone);
        }
    }
}

void board::display_threats_on(position pos) //Debug
{
    for (auto it = _board[pos.x][pos.y].second.begin(); it != _board[pos.x][pos.y].second.end(); it++) {
        std::cout << "display threat" << std::endl;
        it->get()->display_threat(pos);
    }
    int score = evaluate_threat(&_board[pos.x][pos.y].second);
    std::cout << "DEBUG score: " << score << std::endl;
}

void board::display_threats(int min, int max) //Debug
{
    for (auto it = _threat.begin(); it != _threat.end(); it++) {
        if (it->get()->get_threat_level() >= min && it->get()->get_threat_level() <= max)
            it->get()->display_threat(position(this->_size + 2, this->_size + 2));
    }
}

void board::display_map(void) //Debug
{
    std::cout << "    ";
    for (int i = 0; i < _size; i++) {
        std::cout << i << " ";
        if (i < 10)
            std::cout << " ";
    }
    std::cout << std::endl;
    for (int i = 0; i < _size; i++) {
        std::cout << i << ": ";
        if (i < 10)
            std::cout << " ";
        for (int j = 0; j < _size; j++) {
            std::cout << _board[i][j].first << "  ";
        }
        std::cout << std::endl;
    }
}

void board::create_threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
{
    // std::cout << "DEBUG Creating threat" << std::endl;
    std::shared_ptr<threat> new_threat = std::make_shared<threat>(a, b, c, d, e, player_team);
    // threat new_threat(a, b, c, d, e, player_team);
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

int board::evaluate_threat(std::vector<std::shared_ptr<threat>> *threats) {
    int ally_threat_1_cnt = 0;
    int ally_threat_2_cnt = 0;
    int ally_threat_3_cnt = 0;
    int ally_threat_4_cnt = 0;
    int enemy_threat_1_cnt = 0;
    int enemy_threat_2_cnt = 0;
    int enemy_threat_3_cnt = 0;
    int enemy_threat_4_cnt = 0;

    //iterate though all threats
    for (auto it = threats->begin(); it != threats->end(); it++) {
        // std::cout << "DEBUG threat level: " << it->get_threat_level() << std::endl;
        int tmp = it->get()->get_threat_level();
        if (tmp == DEAD_THREAT)
            continue;
        if (tmp == 1) {
            if (it->get()->get_player_team() == OWN)
                ally_threat_1_cnt++;
            else
                enemy_threat_1_cnt++;
        } else if (tmp == 2) {
            if (it->get()->get_player_team() == OWN)
                ally_threat_2_cnt++;
            else
                enemy_threat_2_cnt++;
        } else if (tmp == 3) {
            if (it->get()->get_player_team() == OWN)
                ally_threat_3_cnt++;
            else
                enemy_threat_3_cnt++;
        } else if (tmp == 4) {
            if (it->get()->get_player_team() == OWN)
                ally_threat_4_cnt++;
            else
                enemy_threat_4_cnt++;
        }
    } //Should calculate the max possible value of the operation below to change those values accordingly, for now they are voluntarily overestimated to avoid any non-wanted behavior
    if (ally_threat_4_cnt > 0) {
        std::cout << "DEBUG We won 1000000" << std::endl;
        return 1000000;
    }
    if (enemy_threat_4_cnt > 0) {
        std::cout << "DEBUG We save ourself 999999" << std::endl;
        return 999999;
    }
    // if (ally_threat_3_cnt > 1) {
    //     std::cout << "DEBUG We will win 999998" << std::endl;
    //     return 999998;
    // }
    // if (enemy_threat_3_cnt > 1) {
    //     std::cout << "DEBUG We might lose 999997" << std::endl;
    //     return 999997;
    // }
    // if (ally_threat_3_cnt > 0 && ally_threat_2_cnt > 1) {
    //     std::cout << "DEBUG We will win 999996" << std::endl;
    //     return 999996;
    // }
    // if (enemy_threat_3_cnt > 0 && enemy_threat_2_cnt > 1) {
    //     std::cout << "DEBUG We might lose 999995" << std::endl;
    //     return 999995;
    // }
    // if (ally_threat_2_cnt > 2) {
    //     std::cout << "DEBUG We will win 999994" << std::endl;
    //     return 999994;
    // }
    // if (enemy_threat_2_cnt > 2) {
    //     std::cout << "DEBUG We might lose 999993" << std::endl;
    //     return 999993;
    // }
    // std::cout << "DEBUG We are calculating the score" << std::endl;
    
    return (ally_threat_3_cnt * 1000 + ally_threat_2_cnt * 100 + ally_threat_1_cnt * 10 + enemy_threat_3_cnt * 999 + enemy_threat_2_cnt * 99 + enemy_threat_1_cnt * 9);
}

