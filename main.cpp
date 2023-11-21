/*
** EPITECH PROJECT, 2023
** B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
** File description:
** main
*/

#include "board.hpp"
#include "useful.hpp"
#include <iostream>
#include <vector>


std::vector<std::string> split_string(std::string s, char c)
{   
    std::vector<std::string> split;
    std::string tmp;
    for (auto it = s.begin(); it != s.end(); it++) {
        if (*it == c) {
            split.push_back(tmp);
            tmp.clear();
        } else {
            tmp.push_back(*it);
        }
    }
    split.push_back(tmp);
    return split;
}

bool isNumber(std::string str)
{
    for (int i = 0; i < str.size(); i++)
        if (!std::isdigit(str[i]))
            return false;
    return true;
}

int error_handling_protocol(std::string input)
{
    std::vector<std::string> split = split_string(input, ' ');

    if (split[0] == "START") {
        if (split.size() != 2) {
            std::cout << "ERROR" << std::endl;
            return 84;
        }
        if (!isNumber(split[1])) {
            std::cout << "ERROR" << std::endl;
            return 84;
        }
    }
    else if (split[0] == "TURN") {
        if (split.size() != 2)
            return 84;
        std::vector<std::string> mini_split = split_string(split[1], ',');
        if (!isNumber(mini_split[0]) || !isNumber(mini_split[1]))
            return 84;
    }
    else if (split[0] == "BEGIN") {
        if (split.size() != 1)
            return 84;
    }
    else if (split[0] == "BOARD") {
        if (split.size() != 1)
            return 84;
    }
    else if (split[0] == "INFO") {
        if (split.size() != 3)
            return 84;
    }
    else if (split[0] == "END") {
        if (split.size() != 1)
            return 84;
    }
    else if (split[0] == "ABOUT") {
        if (split.size() != 1)
            return 84;
    }
    else if (split[0] == "RECTSTART") {
        if (split.size() != 2)
            return 84;
        std::vector<std::string> mini_split = split_string(split[1], ',');
        if (!isNumber(mini_split[0]) || !isNumber(mini_split[1])) {
            std::cout << "ERROR message - rectangular board is not supported or other error" << std::endl;
            return 84;
        }
    }
    else if (split[0] == "RESTART") {
        if (split.size() != 1)
            return 84;
    }
    else if (split[0] == "TAKEBACK") {
        if (split.size() != 2)
            return 84;
        std::vector<std::string> mini_split = split_string(split[1], ',');
        if (!isNumber(mini_split[0]) || !isNumber(mini_split[1]))
            return 84;
    }
    else if (split[0] == "PLAY") {
        if (split.size() != 2)
            return 84;
        std::vector<std::string> mini_split = split_string(split[1], ',');
        if (!isNumber(mini_split[0]) || !isNumber(mini_split[1]))
            return 84;
    }
    else if (split[0] == "SWAP2BOARD") {
        if (split.size() != 1)
            return 84;
    }
    else {
        return 84; // don't have a key-word in the beginning of the line
    }
    
    return 0;
}


int main(int ac, char **av)
{
    bool debug = false; //Must not be true on the final version as it add illegal output and accept illegal input to debug

    board board(basic_board_size);
    bool stop = false;
    while (stop == false) {
        std::string input;
        std::getline(std::cin, input);
        if (error_handling_protocol(input) == 84) {
            continue;
        }
        if (input == "END")
            stop = true;
        else { // Add START , TURN and BEGIN
            std::vector<std::string> split = split_string(input, ' ');
            if (split[0] == "START" && split.size() == 2) {
                board.restart();
                if (stoi(split[1]) <= 0)
                    std::cout << "ERROR" << std::endl;
                else {
                    board.board_resize(std::stoi(split[1]));
                    std::cout << "OK" << std::endl;
                }
            } else if (split[0] == "TURN") {
                std::vector<std::string> mini_split = split_string(split[1], ',');
                square_board square(stoi(mini_split[0]), stoi(mini_split[1]), OPPONENT);
                board.set_square(square);
                position best_move = board.get_best_move();
                if (best_move.x == -1 && best_move.y == -1)
                    std::cout << "DEBUG did not find any move" << std::endl;
                else {
                    std::cout << best_move.x << "," << best_move.y << std::endl;
                    board.set_square(square_board(best_move.x, best_move.y, OWN));
                }
            } else if (split[0] == "BEGIN") {
                square_board square(10, 10, OWN); //Hard coded for now
                board.set_square(square);
                std::cout << "10,10" << std::endl; //Hard coded for now
            } else if (split[0] == "BOARD") {
                board.restart();
                int mini_stop = false;
                while (mini_stop == false) {
                    std::string input2;
                    std::getline(std::cin, input2);
                    if (input2 == "DONE")
                        mini_stop = true;
                    if (debug == true && input2 == "DONES") { //Debug
                        mini_stop = 3;
                        continue;
                    }
                    else {
                        std::vector<std::string> split2 = split_string(input2, ',');
                        if (split2.size() == 3) {
                            square_board square(std::stoi(split2[0]), std::stoi(split2[1]), static_cast<stone>(std::stoi(split2[2])));
                            board.set_square(square);
                        }
                    }
                }
                if (debug == true && mini_stop == 3) //Debug
                    continue;
                position best_move = board.get_best_move();
                if (best_move.x == -1 && best_move.y == -1)
                    std::cout << "DEBUG did not find any move" << std::endl;
                else {
                    std::cout << best_move.x << "," << best_move.y << std::endl;
                    board.set_square(square_board(best_move.x, best_move.y, OWN));
                }
            } else if (split[0] == "ABOUT") {
                std::cout << "name=\" IA pas d espoirs\", version=\"1.0\", author=\" IA pas d espoirs l equipe\"" << std::endl;
            }
            else if (debug == true && split[0] == "TT") //TT for Threat Testing  //Debug
            {
                std::vector<std::string> mini_split = split_string(split[1], ',');
                board.display_threats_on(position(stoi(mini_split[0]), stoi(mini_split[1])));
            } else if (debug == true && split[0] == "MAP") {
                board.display_map();
            } else if (debug == true && split[0] == "DT") {
                std::vector<std::string> mini_split = split_string(split[1], ',');
                board.display_threats(stoi(mini_split[0]), stoi(mini_split[1]));
            }
        }
    }
}
