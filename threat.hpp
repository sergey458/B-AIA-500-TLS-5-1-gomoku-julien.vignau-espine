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

constexpr int NO_LONGER_A_THREAT = 0;
constexpr int STILL_A_THREAT = 1;
constexpr int NOT_CONCERNED = 2;

constexpr int DEAD_THREAT = -1;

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
        void kill_threat(void);
        int get_threat_level(void);
        void display_threat(position);
        stone get_player_team(void) {return _player_team;};

    bool operator==(const threat& other) const {
        if (this->_pos[0] == other._pos[0] && this->_pos[1] == other._pos[1])
            return true;
        return false;
    }
    bool operator!=(const threat& other) const {
        return !(*this == other);
    }
};

#endif /* !THREAT_HPP_ */
