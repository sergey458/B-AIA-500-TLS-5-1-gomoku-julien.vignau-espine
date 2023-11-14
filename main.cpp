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


int main(int ac, char **av)
{
    board board(basic_board_size);
    bool stop = false;
    while (stop == false) {
        std::string input;
        std::getline(std::cin, input);
        if (input == "END")
            stop = true;
        else { // Add START , TURN and BEGIN
            std::vector<std::string> split = split_string(input, ' ');
            if (split[0] == "START" && split.size() == 2) {
                board.restart();
                if (stoi(split[1]) <= 0)
                    std::cout << "ERROR message - unsupported size or other error" << std::endl;
                else {
                    board.board_resize(std::stoi(split[1])); //Need to check if split[1] is an int
                    std::cout << "OK - everything is good" << std::endl;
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
                bool mini_stop = false;
                while (mini_stop == false) {
                    std::string input2;
                    std::getline(std::cin, input2);
                    if (input2 == "DONE")
                        mini_stop = true;
                    else {
                        std::vector<std::string> split2 = split_string(input2, ',');
                        if (split2.size() == 3) {
                            square_board square(std::stoi(split2[0]), std::stoi(split2[1]), static_cast<stone>(std::stoi(split2[2])));
                            board.set_square(square);
                        }
                    }
                }
                position best_move = board.get_best_move();
                if (best_move.x == -1 && best_move.y == -1)
                    std::cout << "DEBUG did not find any move" << std::endl;
                else {
                    std::cout << best_move.x << "," << best_move.y << std::endl;
                    board.set_square(square_board(best_move.x, best_move.y, OWN));
                }
            } else if (split[0] == "ABOUT") {
                std::cout << "name=\"Gomoku\", version=\"1.0\", author=\"Ratio ?\"" << std::endl;
            }
        }
    }
}
