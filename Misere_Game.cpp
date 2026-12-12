#include "Misere_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>


MisereBoard::MisereBoard() {
    for (auto& row : grid) {
        row.fill(EMPTY);
    }
    moves_count = 0;
}

bool MisereBoard::has_three_in_row(char sym) const {
    for (int r = 0; r < ROWS; ++r) {
        if (grid[r][0] == sym && grid[r][1] == sym && grid[r][2] == sym)
            return true;
    }
    for (int c = 0; c < COLS; ++c) {
        if (grid[0][c] == sym && grid[1][c] == sym && grid[2][c] == sym)
            return true;
    }
    if (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym)
        return true;
    if (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym)
        return true;

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (grid[r][c] != EMPTY) return false;
    if (sym != 'X' && sym != 'O') return false;

    grid[r][c] = sym;
    ++moves_count;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (grid[r][c] == EMPTY) return false;

    grid[r][c] = EMPTY;
    --moves_count;
    return true;
}

bool MisereBoard::is_lose(char sym) const {
    return has_three_in_row(sym);
}

bool MisereBoard::is_win(char sym) const {
    char opp = (sym == 'X') ? 'O' : 'X';
    return has_three_in_row(opp);
}

bool MisereBoard::is_draw() const {
    if (has_three_in_row('X') || has_three_in_row('O')) return false;
    return moves_count == ROWS * COLS;
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char sym) const {
    std::vector<bgf::Move<char>> moves;
    if (has_three_in_row('X') || has_three_in_row('O')) return moves;

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (grid[r][c] == EMPTY) {
                moves.emplace_back(r, c, sym);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> MisereBoard::get_display_matrix() const {
    std::vector<std::vector<char>> out(ROWS, std::vector<char>(COLS, EMPTY));
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            out[r][c] = grid[r][c];
        }
    }
    return out;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}


MisereMinimaxPlayer::MisereMinimaxPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      ai_sym(symbol),
      human_sym(symbol == 'X' ? 'O' : 'X') {}

int MisereMinimaxPlayer::minimax(MisereBoard& board, int depth, bool is_max, int alpha, int beta) {
    if (board.is_lose(ai_sym)) return -100 + depth;
    if (board.is_lose(human_sym)) return 100 - depth;
    if (board.is_draw()) return 0;

    char turn_sym = is_max ? ai_sym : human_sym;
    auto moves = board.get_valid_moves(turn_sym);
    if (moves.empty()) return 0;

    if (is_max) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            board.update_board(m);
            int score = minimax(board, depth + 1, false, alpha, beta);
            board.undo_move(m);
            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            board.update_board(m);
            int score = minimax(board, depth + 1, true, alpha, beta);
            board.undo_move(m);
            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

bgf::Move<char> MisereMinimaxPlayer::choose_move() {
    auto copy_ptr = this->boardPtr->clone();
    auto* b = dynamic_cast<MisereBoard*>(copy_ptr.get());
    auto moves = b->get_valid_moves(ai_sym);

    bgf::Move<char> best_move = moves.front();
    int best_val = std::numeric_limits<int>::min();

    for (const auto& m : moves) {
        b->update_board(m);
        int val = minimax(*b, 0, false, std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        b->undo_move(m);
        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }
    return best_move;
}


bgf::Move<char> MisereConsoleUI::get_human_move(bgf::Player<char>& player) {
    int r = 0, c = 0;
    this->display_message(player.get_name() + " (" + std::string(1, player.get_symbol()) +
                          ") - Avoid 3 in a row! Enter row and col (0-2): ");
    std::cin >> r >> c;
    return bgf::Move<char>(r, c, player.get_symbol());
}
