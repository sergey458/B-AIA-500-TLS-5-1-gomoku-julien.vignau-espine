/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** threat
*/

#include "threat.hpp"
#include "board.hpp"

threat::threat()
{
}

void threat::update_threat(square_board *last_move)
{
    if (last_move->_stone == OWN) {
    //Iterate throught opp_low_threat
        for (int i = 0; i < opp_low_threat.size(); i++) {
            for (int j = 0; j < opp_low_threat[i].size(); j++) {
                if (opp_low_threat[i][j] == last_move->_pos) {
                    opp_low_threat[i].erase(opp_low_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < opp_threat.size(); i++) {
            for (int j = 0; j < opp_threat[i].size(); j++) {
                if (opp_threat[i][j] == last_move->_pos) {
                    opp_threat[i].erase(opp_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < opp_high_threat.size(); i++) {
            for (int j = 0; j < opp_high_threat[i].size(); j++) {
                if (opp_high_threat[i][j] == last_move->_pos) {
                    opp_high_threat[i].erase(opp_high_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < own_high_threat.size(); i++) {
            for (int j = 0; j < own_high_threat[i].size(); j++) {
                if (own_high_threat[i][j] == last_move->_pos) {
                    //Won
                    own_high_threat[i].erase(own_high_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < own_threat.size(); i++) {
            for (int j = 0; j < own_threat[i].size(); j++) {
                if (own_threat[i][j] == last_move->_pos) {
                    own_high_threat.push_back(own_threat[i]);
                    own_threat[i].erase(own_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < own_low_threat.size(); i++) {
            for (int j = 0; j < own_low_threat[i].size(); j++) {
                if (own_low_threat[i][j] == last_move->_pos) {
                    own_threat.push_back(own_low_threat[i]);
                    own_low_threat[i].erase(own_low_threat[i].begin() + j);
                    break;
                }
            }
        }
    } else if (last_move->_stone == OPPONENT) {
        for (int i = 0; i < own_low_threat.size(); i++) {
            for (int j = 0; j < own_low_threat[i].size(); j++) {
                if (own_low_threat[i][j] == last_move->_pos) {
                    own_low_threat[i].erase(own_low_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < own_threat.size(); i++) {
            for (int j = 0; j < own_threat[i].size(); j++) {
                if (own_threat[i][j] == last_move->_pos) {
                    own_threat[i].erase(own_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < own_high_threat.size(); i++) {
            for (int j = 0; j < own_high_threat[i].size(); j++) {
                if (own_high_threat[i][j] == last_move->_pos) {
                    own_high_threat[i].erase(own_high_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < opp_high_threat.size(); i++) {
            for (int j = 0; j < opp_high_threat[i].size(); j++) {
                if (opp_high_threat[i][j] == last_move->_pos) {
                    //Lost
                    opp_high_threat[i].erase(opp_high_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < opp_threat.size(); i++) {
            for (int j = 0; j < opp_threat[i].size(); j++) {
                if (opp_threat[i][j] == last_move->_pos) {
                    opp_high_threat.push_back(opp_threat[i]);
                    opp_threat[i].erase(opp_threat[i].begin() + j);
                    break;
                }
            }
        }
        for (int i = 0; i < opp_low_threat.size(); i++) {
            for (int j = 0; j < opp_low_threat[i].size(); j++) {
                if (opp_low_threat[i][j] == last_move->_pos) {
                    opp_threat.push_back(opp_low_threat[i]);
                    opp_low_threat[i].erase(opp_low_threat[i].begin() + j);
                    break;
                }
            }
        }
    }
}

void threat::find_threat(board *board, square_board *last_move) {
    int size = board->get_size();

    get_threat(board, size, last_move, position(0, 1));
    get_threat(board, size, last_move, position(1, 1));
    get_threat(board, size, last_move, position(1, 0));
    get_threat(board, size, last_move, position(1, -1));
    get_threat(board, size, last_move, position(0, -1));
    get_threat(board, size, last_move, position(-1, -1));
    get_threat(board, size, last_move, position(-1, 0));
    get_threat(board, size, last_move, position(-1, 1));
}
