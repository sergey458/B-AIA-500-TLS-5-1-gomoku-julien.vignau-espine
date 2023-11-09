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
    NONE = 0,
    OWN = 1,
    OPPONENT = 2,
    ELSE = 3,
    OUT_OF_BOUND = 4
};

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

struct square_board {
    position _pos;
    stone _stone;
    square_board(int init_x, int init_y, stone init_stone) : _pos(init_x, init_y), _stone(init_stone) {};
    square_board() : _pos(0, 0), _stone(NONE) {};
};

class board {
    private:
        std::vector<std::vector<stone>> _board;
        int _size;
    public:
        /**
         * @brief Construct a new board object
         * 
         * @param size 
         */
        board(int size = 20);

        /**
         * @brief Set the board using the given stones
         * 
         * @param stones 
         */
        void set_board(std::vector<square_board> *stones);

        /**
         * @brief Restart the content of the board object
         * 
         */
        void restart(void);

        /**
         * @brief Set a square in the board
         * 
         * @param square 
         */
        void set_square(square_board square);

        /**
         * @brief Get the size of the board
         * 
         * @return int 
         */
        int get_size(void);

        /**
         * @brief Get the stone object
         * 
         * @param pos 
         * @return stone 
         */
        stone get_stone(position pos);

        /**
         * @brief Get the square object
         * 
         * @param pos 
         * @return square_board 
         */
        square_board get_square(position pos);

        ~board();
};

#endif /* !BOARD_HPP_ */
