#include "Word_Game.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <random>

// ==================== WordBoard ====================

WordBoard::WordBoard(const std::string& dic_path) : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dic_path);
}

// Loads 3-letter words (upper-cased) from dic.txt. If the file is missing,
// a small built-in list keeps the game playable.
void WordBoard::load_dictionary(const std::string& path) {
    std::ifstream in(path);
    std::string w;
    while (in >> w) {
        if (w.size() != 3) continue;
        bool ok = true;
        for (char& ch : w) {
            if (!std::isalpha(static_cast<unsigned char>(ch))) { ok = false; break; }
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        if (ok) dictionary.insert(w);
    }
    if (dictionary.empty()) {
        const char* fallback[] = { "CAT", "DOG", "SUN", "BAT", "RAT", "HAT", "MAP", "CAP", "TOP",
                                   "BOX", "PEN", "CUP", "BED", "RED", "BIG", "FUN", "WIN", "TIE",
                                   "ART", "EAT", "TEA", "ATE", "ARE", "ONE", "TWO", "SIX", "TEN" };
        for (const char* f : fallback) dictionary.insert(f);
    }
}

bool WordBoard::is_word(const std::string& w) const {
    if (dictionary.count(w)) return true;
    std::string rev(w.rbegin(), w.rend());
    return dictionary.count(rev) > 0;
}

// True if a line of 3 letters that passes through (x, y) forms a word.
bool WordBoard::completes_word(int x, int y) const {
    auto line_word = [&](int sx, int sy, int dx, int dy) -> bool {
        std::string s;
        for (int k = 0; k < 3; ++k) {
            char c = board[sx + k * dx][sy + k * dy];
            if (c == BLANK) return false;
            s += c;
        }
        return is_word(s);
    };
    if (line_word(x, 0, 0, 1)) return true;              // row
    if (line_word(0, y, 1, 0)) return true;              // column
    if (x == y && line_word(0, 0, 1, 1)) return true;    // main diagonal
    if (x + y == 2 && line_word(0, 2, 1, -1)) return true; // anti diagonal
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(sym)))
        return false;
    board[x][y] = sym;
    ++n_moves;
    last_x = x;
    last_y = y;
    last_made_word = completes_word(x, y);
    return true;
}

// The engine calls is_win(active) right after the active player's move.
// We identify the mover as the player whose move produced the word.
bool WordBoard::is_win(const bgf::Player<char>&) const {
    return last_made_word;
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !last_made_word;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// Moves for the AI / Random player: every empty cell with every letter A-Z would be
// 9*26 moves; to keep Random fair and fast we offer each empty cell with a random-ish
// spread of letters (all 26 letters are available).
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    (void)symbol;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (char c = 'A'; c <= 'Z'; ++c)
                    moves.emplace_back(i, j, c);
    return moves;
}

// ==================== WordAIPlayer ====================

WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const bgf::Board<char>* b = this->get_board_ptr();
    if (!b) return std::nullopt;
    auto candidates = b->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    bgf::Player<char> probe("probe", this->symbol, bgf::PlayerType::AI);

    // 1) A move that completes a word wins immediately.
    for (const auto& m : candidates) {
        auto sim = b->clone();
        if (!sim || !sim->update_board(m)) continue;
        if (sim->is_win(probe)) return m;
    }

    // 2) Otherwise pick a move after which the opponent cannot complete a word.
    std::vector<bgf::Move<char>> safe;
    for (const auto& m : candidates) {
        auto sim = b->clone();
        if (!sim || !sim->update_board(m)) continue;
        bool opp_wins = false;
        for (const auto& om : sim->get_valid_moves(this->symbol)) {
            auto sim2 = sim->clone();
            if (sim2 && sim2->update_board(om) && sim2->is_win(probe)) { opp_wins = true; break; }
        }
        if (!opp_wins) safe.push_back(m);
    }

    static std::mt19937 rng{ std::random_device{}() };
    const auto& pool = safe.empty() ? candidates : safe;
    std::uniform_int_distribution<int> dist(0, static_cast<int>(pool.size()) - 1);
    return pool[dist(rng)];
}

// ==================== UI ====================

static std::shared_ptr<bgf::Player<char>> make_word_ai(const std::string& n, char s) {
    return std::make_shared<WordAIPlayer>(n, s);
}

// word_game = true: the human is asked for a letter after the coordinates.
WordUI::WordUI() : GridConsoleUI(3, 2, 2, make_word_ai, "XO", true) {}
