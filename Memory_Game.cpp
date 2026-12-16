#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== MemoryBoard ====================

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

void MemoryBoard::set_reveal_all(bool reveal) {
    reveal_all = reveal;
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || (sym != 'X' && sym != 'O') || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && !is_win(player);
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    if (reveal_all) {
        return board;
    }

    std::vector<std::vector<char>> disp(rows, std::vector<char>(columns, BLANK));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != BLANK) {
                disp[r][c] = HIDDEN;
            }
        }
    }
    return disp;
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

// ==================== MemoryAIPlayer ====================

MemoryAIPlayer::MemoryAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char MemoryAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int MemoryAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            if (!sim_board.update_board(move)) continue;
            best = std::max(best, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            if (!sim_board.update_board(move)) continue;
            best = std::min(best, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> MemoryAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    auto candidates = sim->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        if (!sim->update_board(move)) continue;
        int score = minimax(*sim, 0, false);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== MemoryUI ====================

MemoryUI::MemoryUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MemoryAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
