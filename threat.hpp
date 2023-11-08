/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#ifndef THREAT_HPP_
#define THREAT_HPP_

#include "board.hpp"

class threat {
    private:
        // Threat threatening the opponent
        std::vector <std::vector<position>> own_low_threat; // 2 square_board in a 5 row uninterrupted
        std::vector <std::vector<position>> own_threat; // 3 square_board in a 5 row uninterrupted
        std::vector <std::vector<position>> own_high_threat; // 4 square_board in a 5 row uninterrupted
        // Threat threatening us
        std::vector <std::vector<position>> opp_low_threat; // 2 square_board in a 5 row uninterrupted
        std::vector <std::vector<position>> opp_threat; // 3 square_board in a 5 row uninterrupted
        std::vector <std::vector<position>> opp_high_threat; // 4 square_board in a 5 row uninterrupted
    public:
        threat();
        void find_threat(board *board, square_board *last_move);
        void update_threat(square_board *last_move);
        ~threat();
};


#endif /* !THREAT_HPP_ */
