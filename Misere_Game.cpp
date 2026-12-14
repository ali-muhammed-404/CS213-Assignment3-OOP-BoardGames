#include "Misere_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, EMPTY) {}

bool MisereBoard::has_three_in_row(char sym) const {
    for (int r = 0; r < rows; ++r) {
        if (board[r][0] == sym && board[r][1] == sym && board[r][2] == sym)
            return true;
    }
    for (int c = 0; c < columns; ++c) {
        if (board[0][c] == sym && board[1][c] == sym && board[2][c] == sym)
            return true;
    }
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
        return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
        return true;

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c)) return false;
    if (board[r][c] != EMPTY) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == EMPTY) return false;

    board[r][c] = EMPTY;
    --n_moves;
    return true;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_row(player.get_symbol());
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return has_three_in_row(opp);
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const {
    if (has_three_in_row('X') || has_three_in_row('O')) return false;
    return n_moves == rows * columns;
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (has_three_in_row('X') || has_three_in_row('O')) return moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == EMPTY) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> MisereBoard::get_display_matrix() const {
    return board;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

MisereMinimaxPlayer::MisereMinimaxPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      ai_sym(symbol),
      human_sym(symbol == 'X' ? 'O' : 'X') {}

int MisereMinimaxPlayer::minimax(MisereBoard& b, int depth, bool is_max, int alpha, int beta) {
    bgf::Player<char> ai_p("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> hu_p("HU", human_sym, bgf::PlayerType::HUMAN);

    if (b.is_lose(ai_p)) return -100 + depth;
    if (b.is_lose(hu_p)) return 100 - depth;
    if (b.is_draw(ai_p)) return 0;

    char turn_sym = is_max ? ai_sym : human_sym;
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return 0;

    if (is_max) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            b.update_board(m);
            int score = minimax(b, depth + 1, false, alpha, beta);
            b.undo_move(m);
            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            b.update_board(m);
            int score = minimax(b, depth + 1, true, alpha, beta);
            b.undo_move(m);
            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* cur = this->get_board_ptr();
    if (!cur) return std::nullopt;

    auto copy_ptr = cur->clone();
    auto* b = dynamic_cast<MisereBoard*>(copy_ptr.get());
    if (!b) return std::nullopt;

    auto moves = b->get_valid_moves(ai_sym);
    if (moves.empty()) return std::nullopt;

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

MisereConsoleUI::MisereConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'X', 'O'};
    std::string labels[2] = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType ptype = prompt_player_type(labels[i]);
        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (ptype == bgf::PlayerType::AI) {
            players[i] = std::make_shared<MisereMinimaxPlayer>(name, syms[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = 0, c = 0;
    display_message(player.get_name() + " (" + std::string(1, player.get_symbol()) +
                    ") - Avoid 3 in a row! Enter row and col (0-2): ");
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
