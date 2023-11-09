/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#ifndef THREAT_HPP_
#define THREAT_HPP_

#include "board.hpp"

const int NO_LONGER_A_THREAT = 0;
const int STILL_A_THREAT = 1;
const int NOT_CONCERNED = 2;

class threats {
    private:
        std::vector<position> _pos;
        int _threat_level;
        stone _player_team;
        bool _threat_type[5];
    public:
        threats(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team);
        int update_threat(square_board *last_move);
        void set_threat_type(int index, square_board *square);

    bool operator==(const threats& other) const {
        if (this->_pos[0] == other._pos[0] && this->_pos[1] == other._pos[1])
            return true;
        return false;
    }
};

class threat {
    private:
        std::vector<threats> _threats;
    public:
        threat();
        void find_threat(board *board, square_board *last_move);
        void update_threat(square_board *last_move);
        void get_threat(board *, int *, square_board *, position, position);
        void create_threats(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team);
        ~threat();
};

#endif /* !THREAT_HPP_ */
