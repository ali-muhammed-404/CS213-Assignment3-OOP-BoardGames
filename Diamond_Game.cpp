#include "Diamond_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cmath>

bool DiamondBoard::is_diamond_cell(int r, int c) {
    if (r < 0 || r >= 5 || c < 0 || c >= 5) return false;
    return (std::abs(r - 2) + std::abs(c - 2)) <= 2;
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLOCKED) {
    valid_cells_count = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = EMPTY;
                ++valid_cells_count;
            }
        }
    }
}

std::vector<DiamondBoard::LineInfo> DiamondBoard::collect_lines(char sym) const {
    std::vector<LineInfo> lines;
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    const Dir dirs[4] = {Dir::HORIZ, Dir::VERT, Dir::DIAG_MAIN, Dir::DIAG_ANTI};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_diamond_cell(r, c) || board[r][c] != sym) continue;

            for (int d = 0; d < 4; ++d) {
                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                if (is_diamond_cell(prev_r, prev_c) && board[prev_r][prev_c] == sym)
                    continue;

                std::vector<std::pair<int, int>> seq;
                int cr = r, cc = c;
                while (is_diamond_cell(cr, cc) && board[cr][cc] == sym) {
                    seq.emplace_back(cr, cc);
                    cr += dr[d];
                    cc += dc[d];
                }

                int n = static_cast<int>(seq.size());
                for (int target_len : {3, 4}) {
                    if (n >= target_len) {
                        for (int start = 0; start <= n - target_len; ++start) {
                            std::vector<std::pair<int, int>> sub(
                                seq.begin() + start,
                                seq.begin() + start + target_len
                            );
                            lines.push_back({target_len, dirs[d], std::move(sub)});
                        }
                    }
                }
            }
        }
    }
    return lines;
}

int DiamondBoard::shared_cells_count(const LineInfo& a, const LineInfo& b) {
    int shared = 0;
    for (const auto& pa : a.cells) {
        for (const auto& pb : b.cells) {
            if (pa == pb) ++shared;
        }
    }
    return shared;
}

bool DiamondBoard::check_win_symbol(char sym) const {
    auto lines = collect_lines(sym);
    for (const auto& l3 : lines) {
        if (l3.len != 3) continue;
        for (const auto& l4 : lines) {
            if (l4.len != 4) continue;
            if (l3.dir != l4.dir && shared_cells_count(l3, l4) <= 1) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond_cell(r, c)) return false;
    if (board[r][c] != EMPTY) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!is_diamond_cell(r, c) || board[r][c] == EMPTY) return false;

    board[r][c] = EMPTY;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return check_win_symbol(player.get_symbol());
}

bool DiamondBoard::is_lose(const bgf::Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return check_win_symbol(opp);
}

bool DiamondBoard::is_draw(const bgf::Player<char>&) const {
    if (check_win_symbol('X') || check_win_symbol('O')) return false;
    return n_moves == valid_cells_count;
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (check_win_symbol('X') || check_win_symbol('O')) return moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c) && board[r][c] == EMPTY) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    return board;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(const std::string& name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      ai_sym(symbol),
      opp_sym(symbol == 'X' ? 'O' : 'X'),
      max_depth(depth) {}

int DiamondMinimaxPlayer::evaluate_board(const DiamondBoard& b) const {
    bgf::Player<char> ai_p("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> op_p("OP", opp_sym, bgf::PlayerType::HUMAN);

    if (b.is_win(ai_p)) return 10000;
    if (b.is_win(op_p)) return -10000;
    if (b.is_draw(ai_p)) return 0;

    const auto& mat = b.get_board_matrix();
    int score = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (!DiamondBoard::is_diamond_cell(r, c)) continue;
            int w = (r == 2 && c == 2) ? 12 : ((std::abs(r - 2) + std::abs(c - 2) == 1) ? 6 : 3);
            if (mat[r][c] == ai_sym) score += w;
            else if (mat[r][c] == opp_sym) score -= w;
        }
    }
    return score;
}

int DiamondMinimaxPlayer::minimax(DiamondBoard& b, int depth, bool is_max, int alpha, int beta) {
    bgf::Player<char> ai_p("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> op_p("OP", opp_sym, bgf::PlayerType::HUMAN);

    if (b.is_win(ai_p)) return 10000 - depth;
    if (b.is_win(op_p)) return -10000 + depth;
    if (b.is_draw(ai_p) || depth >= max_depth) return evaluate_board(b);

    char turn_sym = is_max ? ai_sym : opp_sym;
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return evaluate_board(b);

    if (is_max) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth + 1, false, alpha, beta);
            b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth + 1, true, alpha, beta);
            b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* cur = this->get_board_ptr();
    if (!cur) return std::nullopt;

    auto copy_ptr = cur->clone();
    auto* b = dynamic_cast<DiamondBoard*>(copy_ptr.get());
    if (!b) return std::nullopt;

    auto moves = b->get_valid_moves(ai_sym);
    if (moves.empty()) return std::nullopt;

    bgf::Move<char> best_move = moves.front();
    int best_val = std::numeric_limits<int>::min();

    for (const auto& m : moves) {
        b->update_board(m);
        int val = minimax(*b, 1, false, std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        b->undo_move(m);
        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'X', 'O'};
    std::string labels[2] = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType ptype = prompt_player_type(labels[i]);
        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (ptype == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondMinimaxPlayer>(name, syms[i], 3);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = 0, c = 0;
    display_message(player.get_name() + " (" + std::string(1, player.get_symbol()) +
                    ") - Enter diamond row and col (0-4): ");
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
