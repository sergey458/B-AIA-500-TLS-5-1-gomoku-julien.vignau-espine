/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#include "threat.hpp"
#include "board.hpp"

threat::threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team)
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

int threat::update_threat(square_board *last_move)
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
    return (NOT_CONCERNED);//Should never happen
}

void threat::set_threat_type(int index, square_board *square) //Useless ?
{
    if (square->_stone == NONE)
        this->_threat_type[index] = false;
    else {
        this->_threat_type[index] = true;
        this->_threat_level++;
    }
}

void threat::kill_threat(void)
{
    this->_threat_level = DEAD_THREAT;
}

int threat::get_threat_level(void)
{
    if (this->_threat_level == DEAD_THREAT)
        return DEAD_THREAT;
    return this->_threat_level * 100;
}
