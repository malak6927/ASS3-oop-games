#include "Infinity.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== InfinityBoard ====================

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

std::deque<std::pair<int, int>>& InfinityBoard::moves_for(char symbol) {
    return (symbol == 'X') ? x_moves : o_moves;
}

const std::deque<std::pair<int, int>>& InfinityBoard::moves_for(char symbol) const {
    return (symbol == 'X') ? x_moves : o_moves;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || (sym != 'X' && sym != 'O') || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    auto& hist = moves_for(sym);
    hist.emplace_back(x, y);

    if (n_moves % 3 == 0 && static_cast<int>(hist.size()) > MAX_PIECES_PER_PLAYER) {
        auto oldest = hist.front();
        hist.pop_front();
        if (in_bounds(oldest.first, oldest.second) && board[oldest.first][oldest.second] == sym) {
            board[oldest.first][oldest.second] = BLANK;
        }
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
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

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;

    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_probe("Opponent", opp, bgf::PlayerType::HUMAN);
    if (is_win(opp_probe)) return false;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) return false;
        }
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(rows * columns);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== InfinityAIPlayer ====================

InfinityAIPlayer::InfinityAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char InfinityAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int InfinityAIPlayer::evaluate(const bgf::Board<char>& sim_board, int depth) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;

    int score = 0;
    if (sim_board.get_cell(1, 1) == this->symbol) score += 3;
    else if (sim_board.get_cell(1, 1) == opponent_symbol()) score -= 3;

    return score;
}

int InfinityAIPlayer::search(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe) || sim_board.is_win(opp_probe) ||
        sim_board.is_draw(self_probe) || depth >= max_depth) {
        return evaluate(sim_board, depth);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        auto moves = sim_board.get_valid_moves(this->symbol);
        if (moves.empty()) return evaluate(sim_board, depth);

        for (const auto& move : moves) {
            auto next = sim_board.clone();
            if (!next || !next->update_board(move)) continue;
            best = std::max(best, search(*next, depth + 1, max_depth, false));
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        if (moves.empty()) return evaluate(sim_board, depth);

        for (const auto& move : moves) {
            auto next = sim_board.clone();
            if (!next || !next->update_board(move)) continue;
            best = std::min(best, search(*next, depth + 1, max_depth, true));
        }
        return best;
    }
}

std::optional<bgf::Move<char>> InfinityAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    constexpr int MAX_SEARCH_DEPTH = 6;

    for (const auto& move : candidates) {
        auto next = board->clone();
        if (!next || !next->update_board(move)) continue;

        int score = search(*next, 1, MAX_SEARCH_DEPTH, false);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== InfinityUI ====================

InfinityUI::InfinityUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<InfinityAIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char>& player) {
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
