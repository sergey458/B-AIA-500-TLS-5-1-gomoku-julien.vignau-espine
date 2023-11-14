/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** useful
*/

#ifndef USEFUL_HPP_
#define USEFUL_HPP_

struct position {
    int x;
    int y;
    position(int init_x, int init_y) : x(init_x), y(init_y) {};

    bool operator==(const position& other) const {
        return (x == other.x) && (y == other.y);
    }

    bool operator!=(const position& other) const {
        return !(*this == other);
    }

    position operator+(const position& other) const {
        return position(x + other.x, y + other.y);
    }
    
    position operator*(const int& other) const {
        return position(x * other, y * other);
    }
};

enum stone {
    NONE = 0,
    OWN = 1,
    OPPONENT = 2,
    ELSE = 3,
    OUT_OF_BOUND = 4
};

struct square_board {
    position _pos;
    stone _stone;
    square_board(int init_x, int init_y, stone init_stone) : _pos(init_x, init_y), _stone(init_stone) {};
    square_board() : _pos(0, 0), _stone(NONE) {};
};

#endif /* !USEFUL_HPP_ */
