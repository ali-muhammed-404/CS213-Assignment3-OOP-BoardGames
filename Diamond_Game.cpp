#include "Diamond_Game.h"
#include <iostream>
#include <cmath>


bool DiamondBoard::is_diamond_cell(int r, int c) {
    if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) return false;
    return (std::abs(r - 2) + std::abs(c - 2)) <= 2;
}

DiamondBoard::DiamondBoard() {
    valid_cells_count = 0;
    placed_count = 0;
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (is_diamond_cell(r, c)) {
                grid[r][c] = EMPTY;
                ++valid_cells_count;
            } else {
                grid[r][c] = BLOCKED;
            }
        }
    }
}

std::vector<DiamondBoard::LineInfo> DiamondBoard::collect_lines(char sym) const {
    std::vector<LineInfo> lines;
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    const Dir dirs[4] = {Dir::HORIZ, Dir::VERT, Dir::DIAG_MAIN, Dir::DIAG_ANTI};

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (!is_diamond_cell(r, c) || grid[r][c] != sym) continue;

            for (int d = 0; d < 4; ++d) {
                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                if (is_diamond_cell(prev_r, prev_c) && grid[prev_r][prev_c] == sym)
                    continue;

                std::vector<std::pair<int, int>> seq;
                int cr = r, cc = c;
                while (is_diamond_cell(cr, cc) && grid[cr][cc] == sym) {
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

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond_cell(r, c)) return false;
    if (grid[r][c] != EMPTY) return false;
    if (sym != 'X' && sym != 'O') return false;

    grid[r][c] = sym;
    ++placed_count;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!is_diamond_cell(r, c) || grid[r][c] == EMPTY) return false;

    grid[r][c] = EMPTY;
    --placed_count;
    return true;
}

bool DiamondBoard::is_win(char sym) const {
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

bool DiamondBoard::is_lose(char sym) const {
    char opp = (sym == 'X') ? 'O' : 'X';
    return is_win(opp);
}

bool DiamondBoard::is_draw() const {
    if (is_win('X') || is_win('O')) return false;
    return placed_count == valid_cells_count;
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char sym) const {
    std::vector<bgf::Move<char>> moves;
    if (is_win('X') || is_win('O')) return moves;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (is_diamond_cell(r, c) && grid[r][c] == EMPTY) {
                moves.emplace_back(r, c, sym);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    std::vector<std::vector<char>> out(SIZE, std::vector<char>(SIZE, BLOCKED));
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            out[r][c] = grid[r][c];
        }
    }
    return out;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}


bgf::Move<char> DiamondConsoleUI::get_human_move(bgf::Player<char>& player) {
    int r = 0, c = 0;
    this->display_message(player.get_name() + " (" + std::string(1, player.get_symbol()) +
                          ") - Enter diamond cell row and col (0-4): ");
    std::cin >> r >> c;
    return bgf::Move<char>(r, c, player.get_symbol());
}
