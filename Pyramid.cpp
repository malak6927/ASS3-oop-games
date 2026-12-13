#include "pyramid.h"
#include <iostream>
#include <limits>

// Constructor
PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, ' ') {
}

// Check if the cell belongs to the pyramid
bool PyramidBoard::is_valid_cell(int row, int column) const {

    if (!in_bounds(row, column)) {
        return false;
    }

    if (row == 0 && column == 2) {
        return true;
    }

    if (row == 1 && column >= 1 && column <= 3) {
        return true;
    }

    if (row == 2) {
        return true;
    }

    return false;
}

// Add player's move
bool PyramidBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int column = move.get_y();

    if (!is_valid_cell(row, column)) {
        return false;
    }

    if (board[row][column] != ' ') {
        return false;
    }

    board[row][column] = move.get_symbol();

    n_moves++;

    return true;
}

// Check if the player wins
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {

    char playerSymbol = player.get_symbol();

    // Check horizontal lines
    for (int row = 0; row < 3; row++) {

        for (int column = 0; column < 3; column++) {

            if (is_valid_cell(row, column) &&
                is_valid_cell(row, column + 1) &&
                is_valid_cell(row, column + 2)) {

                if (board[row][column] == playerSymbol &&
                    board[row][column + 1] == playerSymbol &&
                    board[row][column + 2] == playerSymbol) {

                    return true;
                }
            }
        }
    }

    // Check vertical and diagonal lines
    int rowChange[4] = { 1, 1, 1, 1 };
    int columnChange[4] = { 0, 1, -1, 0 };

    for (int row = 0; row < 3; row++) {

        for (int column = 0; column < 5; column++) {

            for (int direction = 0; direction < 3; direction++) {

                int secondRow = row + rowChange[direction];
                int secondColumn = column + columnChange[direction];

                int thirdRow = row + 2 * rowChange[direction];
                int thirdColumn = column + 2 * columnChange[direction];

                if (is_valid_cell(row, column) &&
                    is_valid_cell(secondRow, secondColumn) &&
                    is_valid_cell(thirdRow, thirdColumn)) {

                    if (board[row][column] == playerSymbol &&
                        board[secondRow][secondColumn] == playerSymbol &&
                        board[thirdRow][thirdColumn] == playerSymbol) {

                        return true;
                    }
                }
            }
        }
    }

    return false;
}

// Check draw
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves == 9 && !is_win(player)) {
        return true;
    }

    return false;
}

// ================= PyramidConsoleUI =================

// Constructor
PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Create two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players() {

    std::string firstPlayerName = prompt_player_name("Player X");

    std::string secondPlayerName = prompt_player_name("Player O");

    std::shared_ptr<bgf::Player<char>> firstPlayer =
        std::make_shared<bgf::Player<char>>(
            firstPlayerName, 'X', bgf::PlayerType::HUMAN
        );

    std::shared_ptr<bgf::Player<char>> secondPlayer =
        std::make_shared<bgf::Player<char>>(
            secondPlayerName, 'O', bgf::PlayerType::HUMAN
        );

    return { firstPlayer, secondPlayer };
}

// Get player's move
std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row;
    int column;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")";

    std::cout << "\nEnter row and column (0 to 2, 0 to 4): ";

    while (!(std::cin >> row >> column) ||
        row < 0 || row > 2 ||
        column < 0 || column > 4) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter row and column again: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}