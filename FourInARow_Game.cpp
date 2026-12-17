#include "FourInARow_Game.h"
#include <iostream>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, '.') {}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (column < 0 || column >= 7) {
        return false;
    }


    for (int row = 5; row >= 0; row--) {
        if (board[row][column] == '.') {
            board[row][column] = symbol;
            n_moves = n_moves + 1;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

  
    for (int row = 0; row < 6; row++) {
        for (int column = 0; column < 4; column++) {
            if (board[row][column] == symbol &&
                board[row][column + 1] == symbol &&
                board[row][column + 2] == symbol &&
                board[row][column + 3] == symbol) {
                return true;
            }
        }
    }

    
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 7; column++) {
            if (board[row][column] == symbol &&
                board[row + 1][column] == symbol &&
                board[row + 2][column] == symbol &&
                board[row + 3][column] == symbol) {
                return true;
            }
        }
    }

   
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 4; column++) {
            if (board[row][column] == symbol &&
                board[row + 1][column + 1] == symbol &&
                board[row + 2][column + 2] == symbol &&
                board[row + 3][column + 3] == symbol) {
                return true;
            }
        }
    }

   
    for (int row = 3; row < 6; row++) {
        for (int column = 0; column < 4; column++) {
            if (board[row][column] == symbol &&
                board[row - 1][column + 1] == symbol &&
                board[row - 2][column + 2] == symbol &&
                board[row - 3][column + 3] == symbol) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 42) && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int column = 0; column < 7; column++) {
        if (board[0][column] == '.') {
            moves.push_back(bgf::Move<char>(0, column, symbol));
        }
    }
    return moves;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto player1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
    auto player2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    return { player1, player2 };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int column;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") - enter column (0-6): ";
    std::cin >> column;
    return bgf::Move<char>(0, column, player.get_symbol());
}
