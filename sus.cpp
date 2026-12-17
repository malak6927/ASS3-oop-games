#include "SUS_Game.h"
#include <iostream>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

int SUSBoard::checkPoints(int row, int column) const {
    int points = 0;

   
    if (board[row][0] == 'S' && board[row][1] == 'U' && board[row][2] == 'S') {
        points = points + 1;
    }

    if (board[0][column] == 'S' && board[1][column] == 'U' && board[2][column] == 'S') {
        points = points + 1;
    }

  
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        if (row == column) {
            points = points + 1;
        }
    }

    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        if (row + column == 2) {
            points = points + 1;
        }
    }

    return points;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char letter = move.get_symbol();

    if (row < 0 || row >= 3 || column < 0 || column >= 3) {
        return false;
    }
    if (board[row][column] != ' ') {
        return false;
    }
    if (letter != 'S' && letter != 'U') {
        return false;
    }

    board[row][column] = letter;
    n_moves = n_moves + 1;

    int gained = checkPoints(row, column);
    if (n_moves % 2 == 1) {
        player1Score = player1Score + gained;
    } else {
        player2Score = player2Score + gained;
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    if (player.get_name() == "Player 1") {
        return player1Score > player2Score;
    } else {
        return player2Score > player1Score;
    }
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return (n_moves == 9) && (player1Score == player2Score);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            if (board[row][column] == ' ') {
                moves.push_back(bgf::Move<char>(row, column, 'S'));
                moves.push_back(bgf::Move<char>(row, column, 'U'));
            }
        }
    }
    return moves;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto player1 = std::make_shared<bgf::Player<char>>("Player 1", 'S', bgf::PlayerType::HUMAN);
    auto player2 = std::make_shared<bgf::Player<char>>("Player 2", 'U', bgf::PlayerType::HUMAN);
    return { player1, player2 };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row;
    int column;
    char letter;

    std::cout << player.get_name() << " - enter row (0-2), column (0-2), letter (S or U): ";
    std::cin >> row >> column >> letter;

    if (letter == 's') letter = 'S';
    if (letter == 'u') letter = 'U';

    return bgf::Move<char>(row, column, letter);
}
