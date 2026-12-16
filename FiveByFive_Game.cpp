#include "FiveByFive_Game.h"

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

// Counts the 3-in-a-row lines of symbol s that include the cell (x, y).
int FiveByFiveBoard::count_triples_through(int x, int y, char s) const {
    int count = 0;
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (const auto& d : dirs) {
        for (int offset = -2; offset <= 0; ++offset) {
            int sx = x + offset * d[0], sy = y + offset * d[1];
            int ex = sx + 2 * d[0],     ey = sy + 2 * d[1];
            if (!in_bounds(sx, sy) || !in_bounds(ex, ey)) continue;
            if (board[sx][sy] == s &&
                board[sx + d[0]][sy + d[1]] == s &&
                board[ex][ey] == s) ++count;
        }
    }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'X' && sym != 'O')) return false;
    if (n_moves >= 24) return false;
    board[x][y] = sym;
    ++n_moves;
    int gained = count_triples_through(x, y, sym);
    if (sym == 'X') score_x += gained; else score_o += gained;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    char sym = board[x][y];
    int gained = count_triples_through(x, y, sym);
    if (sym == 'X') score_x -= gained; else score_o -= gained;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    return get_score(me) > get_score(me == 'X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    return get_score(me) < get_score(me == 'X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    return get_score(me) == get_score(me == 'X' ? 'O' : 'X');
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== AI / UI ====================

// Depth 3 keeps the search fast on a 25-cell board.
FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : GenericMinimaxPlayer(std::move(name), symbol, symbol == 'X' ? 'O' : 'X', 3) {}

static std::shared_ptr<bgf::Player<char>> make_5x5_ai(const std::string& n, char s) {
    return std::make_shared<FiveByFiveAIPlayer>(n, s);
}

FiveByFiveUI::FiveByFiveUI() : GridConsoleUI(3, 4, 4, make_5x5_ai, "XO") {}
