#include "FourByFourXO_Game.h"
#include <iostream>

FourByFourXOBoard::FourByFourXOBoard() : bgf::Board<char>(4, 4, '.') {
    board[0][0] = 'X'; board[0][1] = 'O'; board[0][2] = 'X'; board[0][3] = 'O';
    board[3][0] = 'O'; board[3][1] = 'X'; board[3][2] = 'O'; board[3][3] = 'X';
}

bool FourByFourXOBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fromRow = move.get_from_x().value();
    int fromColumn = move.get_from_y().value();
    int toRow = move.get_x();
    int toColumn = move.get_y();
    char symbol = move.get_symbol();

    if (fromRow < 0 || fromRow >= 4 || fromColumn < 0 || fromColumn >= 4) return false;
    if (toRow < 0 || toRow >= 4 || toColumn < 0 || toColumn >= 4) return false;

    if (board[fromRow][fromColumn] != symbol) return false;
    if (board[toRow][toColumn] != '.') return false;

   
    bool moveUp = (toRow == fromRow - 1 && toColumn == fromColumn);
    bool moveDown = (toRow == fromRow + 1 && toColumn == fromColumn);
    bool moveLeft = (toRow == fromRow && toColumn == fromColumn - 1);
    bool moveRight = (toRow == fromRow && toColumn == fromColumn + 1);

    if (!moveUp && !moveDown && !moveLeft && !moveRight) {
        return false;
    }

    board[fromRow][fromColumn] = '.';
    board[toRow][toColumn] = symbol;
    n_moves = n_moves + 1;
    return true;
}

bool FourByFourXOBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 2; column++) {
            if (board[row][column] == symbol &&
                board[row][column + 1] == symbol &&
                board[row][column + 2] == symbol) {
                return true;
            }
        }
    }

    for (int row = 0; row < 2; row++) {
        for (int column = 0; column < 4; column++) {
            if (board[row][column] == symbol &&
                board[row + 1][column] == symbol &&
                board[row + 2][column] == symbol) {
                return true;
            }
        }
    }

    for (int row = 0; row < 2; row++) {
        for (int column = 0; column < 2; column++) {
            if (board[row][column] == symbol &&
                board[row + 1][column + 1] == symbol &&
                board[row + 2][column + 2] == symbol) {
                return true;
            }
        }
    }

    for (int row = 0; row < 2; row++) {
        for (int column = 2; column < 4; column++) {
            if (board[row][column] == symbol &&
                board[row + 1][column - 1] == symbol &&
                board[row + 2][column - 2] == symbol) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourXOBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves >= 40) && !is_win(player);
}

std::vector<bgf::Move<char>> FourByFourXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int rowDirections[4] = { -1, 1, 0, 0 };
    int columnDirections[4] = { 0, 0, -1, 1 };

    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 4; column++) {
            if (board[row][column] == symbol) {
                for (int i = 0; i < 4; i++) {
                    int nextRow = row + rowDirections[i];
                    int nextColumn = column + columnDirections[i];
                    if (nextRow >= 0 && nextRow < 4 && nextColumn >= 0 && nextColumn < 4) {
                        if (board[nextRow][nextColumn] == '.') {
                            moves.push_back(bgf::Move<char>(nextRow, nextColumn, symbol, row, column));
                        }
                    }
                }
            }
        }
    }
    return moves;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourXOConsoleUI::setup_players() {
    auto player1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
    auto player2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    return { player1, player2 };
}

std::optional<bgf::Move<char>> FourByFourXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fromRow;
    int fromColumn;
    int toRow;
    int toColumn;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") - enter fromRow fromColumn toRow toColumn (0-3): ";
    std::cin >> fromRow >> fromColumn >> toRow >> toColumn;

    return bgf::Move<char>(toRow, toColumn, player.get_symbol(), fromRow, fromColumn);
}
