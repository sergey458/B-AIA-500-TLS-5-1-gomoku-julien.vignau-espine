/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#ifndef BOARD_HPP_
#define BOARD_HPP_

#include <vector>

enum stone {
    OWN = 1,
    OPPONENT = 2,
    ELSE = 3
};

struct square_board {
    int x;
    int y;
    stone _stone;
    square_board(int init_x, int init_y, stone init_stone) : x(init_x), y(init_y), _stone(init_stone) {};
};

class board {
    private:
        std::vector<std::vector<stone>> _board;
    public:
        board(int size = 20);
        void set_board(std::vector<square_board> *stones);
        void restart(void);
        void set_square(square_board square);
        ~board();
};

#endif /* !BOARD_HPP_ */
