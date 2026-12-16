#pragma once

#include "GridGameCommon.h"
#include <set>
#include <string>

// ==================== Game #4: Word Tic-Tac-Toe ====================
// 3x3 board. On each turn the player places ANY letter (A-Z) in an empty cell.
// A player wins when his move completes a 3-letter word (row, column or diagonal,
// read in either direction) that exists in dic.txt.
// If the dictionary file cannot be opened, a small built-in word list is used.
class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::set<std::string> dictionary;
    int last_x = -1;
    int last_y = -1;
    bool last_made_word = false;
    char winner_symbol = 0;       // symbol of the player who completed a word

    bool is_word(const std::string& w) const;
    bool completes_word(int x, int y) const;
    void load_dictionary(const std::string& path);

public:
    explicit WordBoard(const std::string& dic_path = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI for Word Tic-Tac-Toe: takes a winning word if one exists, otherwise
// avoids giving the opponent an immediate word, otherwise plays randomly.
class WordAIPlayer : public bgf::Player<char> {
public:
    WordAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordUI : public GridConsoleUI {
public:
    WordUI();
};
