/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#include "threat.hpp"
#include "board.hpp"

threat::threat()
{
}

void threat::update_threat(square_board *last_move)
{
    for (auto it = this->_threats.rbegin(); it != this->_threats.rend(); ++it) {
        if (it->update_threat(last_move) == NO_LONGER_A_THREAT) {
            auto index = std::distance(this->_threats.begin(), it.base() - 1);
            this->_threats.erase(this->_threats.begin() + index);
        }
    }
}

//TODO: verify if the get_threat function call are with the correct position
void threat::find_threat(board *board, square_board *last_move) {
    int size = board->get_size();
    this->get_threat(board, &size, last_move, position(0, -1), position(0, 1));
    this->get_threat(board, &size, last_move, position(-1, 0), position(1, 0));
    this->get_threat(board, &size, last_move, position(-1, -1), position(1, 1));
    this->get_threat(board, &size, last_move, position(-1, 1), position(1, -1));
}

void threat::get_threat(board *board, int *size, square_board *last_move, position vector_one, position vector_two) {
    square_board line[9];
    for (int i = 1; i < 5; i++) {
        line[i - 1] = board->get_square((last_move->_pos + (vector_one * i)));
        line[4 + i] = board->get_square((last_move->_pos + (vector_two * i)));
    }
    line[4] = board->get_square(last_move->_pos);
    // If 5 in a row are == to last_move->_stone or NONE, create a threat using create_threat
    for (int i = 0; i < 5; i++) {
        if (line[i]._stone == line[i + 1]._stone && line[i + 1]._stone == line[i + 2]._stone && line[i + 2]._stone == line[i + 3]._stone && line[i + 3]._stone == line[i + 4]._stone) {
            if (line[i]._stone == last_move->_stone || line[i]._stone == NONE) {
                this->create_threats(&line[i], &line[i + 1], &line[i + 2], &line[i + 3], &line[i + 4], last_move->_stone);
            }
        }
    }
}

void threat::create_threats(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
{
    threats new_threat(a, b, c, d, e, player_team);
    for (auto it = this->_threats.begin(); it != this->_threats.end(); it++) {
        if (new_threat == *it)
            return;
    }
    this->_threats.push_back(new_threat);
}

threats::threats(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
{
    this->_pos.push_back(a->_pos);
    this->_pos.push_back(b->_pos);
    this->_pos.push_back(c->_pos);
    this->_pos.push_back(d->_pos);
    this->_pos.push_back(e->_pos);
    this->_player_team = player_team;
    this->_threat_level = 0;
    set_threat_type(0, a);
    set_threat_type(1, b);
    set_threat_type(2, c);
    set_threat_type(3, d);
    set_threat_type(4, e);
}

int threats::update_threat(square_board *last_move)
{
    for (int i = 0; i < 5; i++) {
        if (this->_pos[i] == last_move->_pos) {
            if (this->_player_team != last_move->_stone) {
                return (NO_LONGER_A_THREAT);
            } else {
                this->_threat_type[i] = true;
                this->_threat_level++;
                return (STILL_A_THREAT);
            }
        }
    }
    return (NOT_CONCERNED);
}

void threats::set_threat_type(int index, square_board *square)
{
    if (square->_stone == NONE)
        this->_threat_type[index] = false;
    else {
        this->_threat_type[index] = true;
        this->_threat_level++;
    }
}
