#ifndef NUMERICAL_UI_H
#define NUMERICAL_UI_H

#include <string>
#include "NumericalBoard.h"

struct NumericalMove {
    int row;
    int col;
    int number;
};

class NumericalUI {
public:
    void display_board(const NumericalBoard& board) const;
    void display_turn(int player_id, const std::string& player_name) const;
    NumericalMove get_move() const;
    void display_win(int player_id, const std::string& player_name) const;
    void display_draw() const;
    void display_invalid_move() const;
};

#endif
