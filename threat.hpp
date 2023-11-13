/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#ifndef THREAT_HPP_
#define THREAT_HPP_

#include <vector>
#include "useful.hpp"

const int NO_LONGER_A_THREAT = 0;
const int STILL_A_THREAT = 1;
const int NOT_CONCERNED = 2;

class threat {
    private:
        std::vector<position> _pos;
        int _threat_level;
        stone _player_team;
        bool _threat_type[5];
    public:
        threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team);
        int update_threat(square_board *last_move);
        void set_threat_type(int index, square_board *square);

    bool operator==(const threat& other) const {
        if (this->_pos[0] == other._pos[0] && this->_pos[1] == other._pos[1])
            return true;
        return false;
    }
};

#endif /* !THREAT_HPP_ */
