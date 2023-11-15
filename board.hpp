/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** board
*/

#ifndef BOARD_HPP_
#define BOARD_HPP_

#include <vector>
#include <memory>
#include <iostream>
#include "useful.hpp"
#include "threat.hpp"

constexpr int basic_board_size = 20;

class board {
    private:
        std::vector<std::shared_ptr<threat>> _threat;
        std::vector<std::vector<std::pair<stone, std::vector<std::shared_ptr<threat>>>>> _board;
        int _size;
    public:
        /**
         * @brief Construct a new board object
         * 
         * @param size 
         */
        board(int size = 20);

        //resize the board
        void board_resize(int size);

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

        void remove_dead_threats(void);

        /**
         * @brief Find all threat that can be created from the last_move
         * 
         * @param last_move 
         */
        void find_threat(square_board *last_move);

        /**
         * @brief Get the threat object
         * 
         * @param last_move
            * @param dir1
            * @param dir2
         */
        void get_threat(square_board *last_move, position, position);

        /**
         * @brief Create all threats that can be created from the given square
         * 
         * @param square a 
         * @param square b 
         * @param square c 
         * @param square d 
         * @param square e 
         * @param player_team 
         */
        void create_threat(square_board *a, square_board *b, square_board *c, square_board *d, square_board *e, stone player_team);

        int evaluate_threat(std::vector<std::shared_ptr<threat>> *threats);

        position get_best_move();
        void display_threats_on(position pos); //Debug
        void display_map(void); //Debug
        void display_threats(int minimum_level, int maximum_level); //Debug
        ~board();
};

#endif /* !BOARD_HPP_ */
