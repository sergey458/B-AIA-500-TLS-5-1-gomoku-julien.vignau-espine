/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#include "threat.hpp"
#include "board.hpp"
#include "useful.hpp"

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
                this->_threat_level = DEAD_THREAT;
                // std::cout << "DEBUG : threat killed" << last_move->_pos.x << "," << last_move->_pos.y << " stone:" << last_move->_stone << "|";
                // std::cout << this->_pos[0].x << "," << this->_pos[0].y << " " << this->_pos[1].x << "," << this->_pos[1].y << " " << this->_pos[2].x << "," << this->_pos[2].y << " " << this->_pos[3].x << "," << this->_pos[3].y << " " << this->_pos[4].x << "," << this->_pos[4].y << std::endl;
                return (NO_LONGER_A_THREAT);
            } else {
                this->_threat_type[i] = true;
                this->_threat_level++;
                // std::cout << "DEBUG : threat updated" << last_move->_pos.x << "," << last_move->_pos.y << " stone:" << last_move->_stone << "|";
                // std::cout << this->_pos[0].x << "," << this->_pos[0].y << " " << this->_pos[1].x << "," << this->_pos[1].y << " " << this->_pos[2].x << "," << this->_pos[2].y << " " << this->_pos[3].x << "," << this->_pos[3].y << " " << this->_pos[4].x << "," << this->_pos[4].y << std::endl;
                // std::cout << "DEBUG : threat level: " << this->_threat_level << std::endl;
                return (STILL_A_THREAT);
            }
        }
    }
    return (NOT_CONCERNED); //Should never happen (Can't be called if the threat is not concerned)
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

void threat::kill_threat(void) //Useless ?
{
    this->_threat_level = DEAD_THREAT;
}

int threat::get_threat_level(void)
{
    return this->_threat_level;
}

void threat::display_threat(position pos) //Debug
{
    std::cout << "Threat level: " << this->_threat_level << std::endl;
    int smallest_y = pos.y;
    int smallest_x = pos.x;    
    for (int i = 0; i < 5; i++) {
        if (this->_pos[i].y < smallest_y)
            smallest_y = this->_pos[i].y;
        if (this->_pos[i].x < smallest_x)
            smallest_x = this->_pos[i].x;
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            bool found = false;
            bool stone_is_none = true;
            for (int k = 0; k < 5; k++) {
                if (this->_pos[k].y == smallest_y + j && this->_pos[k].x == smallest_x + i) {
                    if (this->_threat_type[k] == true)
                        stone_is_none = false;
                    found = true;
                }
            }
            if (found == true && stone_is_none == false)
                std::cout << "X";
            else if (found == true && stone_is_none == true)
                std::cout << "x";
            else
                std::cout << " ";
            if (j == 4)
                std::cout << std::endl;
        }
    }
}
