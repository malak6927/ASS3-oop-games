#include "Diamond.h"
#include <iostream>
#include <limits>

// Constructor
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, ' ') {
}

// Check if the cell is inside the diamond
bool DiamondBoard::is_valid_cell(int row, int column) const {

    if (!in_bounds(row, column)) {
        return false;
    }

    if (row == 0 && column == 2)
        return true;

    if (row == 1 && column >= 1 && column <= 3)
        return true;

    if (row == 2)
        return true;

    if (row == 3 && column >= 1 && column <= 3)
        return true;

    if (row == 4 && column == 2)
        return true;

    return false;
}

// Check for a line of 3 or 4 symbols
bool DiamondBoard::has_line(
    char playerSymbol,
    int lineLength,
    int direction
) const {

    int rowChange = 0;
    int columnChange = 0;

    if (direction == 0) {
        columnChange = 1;
    }
    else if (direction == 1) {
        rowChange = 1;
    }
    else if (direction == 2) {
        rowChange = 1;
        columnChange = 1;
    }
    else if (direction == 3) {
        rowChange = 1;
        columnChange = -1;
    }

    for (int row = 0; row < 5; row++) {

        for (int column = 0; column < 5; column++) {

            bool lineFound = true;

            for (int cell = 0; cell < lineLength; cell++) {

                int currentRow = row + cell * rowChange;
                int currentColumn = column + cell * columnChange;

                if (!is_valid_cell(currentRow, currentColumn)) {
                    lineFound = false;
                    break;
                }

                if (board[currentRow][currentColumn] != playerSymbol) {
                    lineFound = false;
                    break;
                }
            }

            if (lineFound) {
                return true;
            }
        }
    }

    return false;
}

// Check if the player wins
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {

    char playerSymbol = player.get_symbol();

    bool hasThree[4];
    bool hasFour[4];

    for (int direction = 0; direction < 4; direction++) {

        hasThree[direction] = has_line(playerSymbol, 3, direction);

        hasFour[direction] = has_line(playerSymbol, 4, direction);
    }

    for (int firstDirection = 0; firstDirection < 4; firstDirection++) {

        for (int secondDirection = 0; secondDirection < 4; secondDirection++) {

            if (firstDirection != secondDirection) {

                if (hasThree[firstDirection] && hasFour[secondDirection]) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Check if the game is draw
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves == 13 && !is_win(player)) {
        return true;
    }

    return false;
}

// Add player's move
bool DiamondBoard::update_board(const bgf::Move<char>& move) {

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

// ================= DiamondConsoleUI =================

// Constructor
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Create the two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondConsoleUI::setup_players() {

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

// Get move from the player
std::optional<bgf::Move<char>>
DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row;
    int column;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")";

    std::cout << "\nEnter row and column (0 to 4): ";

    while (!(std::cin >> row >> column)
        || row < 0 || row > 4
        || column < 0 || column > 4) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter numbers from 0 to 4: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}