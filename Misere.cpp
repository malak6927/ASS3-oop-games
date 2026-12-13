#include "Misere.h"
#include <iostream>
#include <limits>

static bool hasThreeInLine(const std::vector<std::vector<char>>& grid, char symbol) {
    for (int i = 0; i < 3; i++) {
        if (grid[i][0] == symbol && grid[i][1] == symbol && grid[i][2] == symbol) {
            return true;
        }
        if (grid[0][i] == symbol && grid[1][i] == symbol && grid[2][i] == symbol) {
            return true;
        }
    }

    if (grid[0][0] == symbol && grid[1][1] == symbol && grid[2][2] == symbol) {
        return true;
    }

    if (grid[0][2] == symbol && grid[1][1] == symbol && grid[2][0] == symbol) {
        return true;
    }

    return false;
}

// ================= MisereBoard =================

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, ' ') {
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();

    if (!in_bounds(row, column)) {
        return false;
    }

    if (board[row][column] != ' ') {
        return false;
    }

    board[row][column] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    char otherSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';
    return hasThreeInLine(board, otherSymbol);
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return hasThreeInLine(board, player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && !is_lose(player) && !is_win(player)) {
        return true;
    }
    return false;
}

// ================= MisereConsoleUI =================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>>
MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row;
    int column;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")";

    std::cout << "\nEnter row and column (0 to 2): ";

    while (!(std::cin >> row >> column)
        || row < 0 || row > 2
        || column < 0 || column > 2) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter numbers from 0 to 2: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}