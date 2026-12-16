#pragma once

#include "GridGameCommon.h"

// ==================== Game #3: 5x5 Tic-Tac-Toe ====================
// 5x5 board, 24 moves are played (one cell stays empty).
// Every three-in-a-row (horizontal, vertical, diagonal) scores one point.
// After 24 moves, the player with more three-in-a-rows wins.
class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_x = 0;
    int score_o = 0;

    int count_triples_through(int x, int y, char s) const;

public:
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const { return symbol == 'X' ? score_x : score_o; }
};

class FiveByFiveAIPlayer : public GenericMinimaxPlayer {
public:
    FiveByFiveAIPlayer(std::string name, char symbol);
};

class FiveByFiveUI : public GridConsoleUI {
public:
    FiveByFiveUI();
};
