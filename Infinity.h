#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_PIECES_PER_PLAYER = 3;

    std::deque<std::pair<int, int>> x_moves;
    std::deque<std::pair<int, int>> o_moves;

    std::deque<std::pair<int, int>>& moves_for(char symbol);
    const std::deque<std::pair<int, int>>& moves_for(char symbol) const;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& sim_board, int depth) const;
    int search(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing) const;

public:
    InfinityAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityUI : public bgf::ConsoleUI<char> {
public:
    InfinityUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
