#include "Numerical_Game.h"
#include <iostream>
#include <sstream>


NumericalBoard::NumericalBoard() {
    for (auto& row : grid) {
        row.fill(EMPTY);
    }
    used_numbers.clear();
    placed_count = 0;
}

bool NumericalBoard::is_odd_symbol(int val) {
    return val == 1 || val == 3 || val == 5 || val == 7 || val == 9;
}

bool NumericalBoard::is_even_symbol(int val) {
    return val == 2 || val == 4 || val == 6 || val == 8;
}

bool NumericalBoard::line_sums_to_15(int a, int b, int c) const {
    return (a != EMPTY && b != EMPTY && c != EMPTY) && (a + b + c == TARGET_SUM);
}

bool NumericalBoard::has_winning_line() const {
    for (int r = 0; r < ROWS; ++r) {
        if (line_sums_to_15(grid[r][0], grid[r][1], grid[r][2])) return true;
    }
    for (int c = 0; c < COLS; ++c) {
        if (line_sums_to_15(grid[0][c], grid[1][c], grid[2][c])) return true;
    }
    if (line_sums_to_15(grid[0][0], grid[1][1], grid[2][2])) return true;
    if (line_sums_to_15(grid[0][2], grid[1][1], grid[2][0])) return true;
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();
    int num = move.get_symbol();

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (grid[r][c] != EMPTY) return false;
    if (num < 1 || num > 9) return false;
    if (used_numbers.count(num)) return false;

    bool odd_turn = (placed_count % 2 == 0);
    if (odd_turn && !is_odd_symbol(num)) return false;
    if (!odd_turn && !is_even_symbol(num)) return false;

    grid[r][c] = num;
    used_numbers.insert(num);
    ++placed_count;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (grid[r][c] == EMPTY) return false;

    used_numbers.erase(grid[r][c]);
    grid[r][c] = EMPTY;
    --placed_count;
    return true;
}

bool NumericalBoard::is_win(int /*sym*/) const {
    return has_winning_line();
}

bool NumericalBoard::is_lose(int /*sym*/) const {
    return false;
}

bool NumericalBoard::is_draw() const {
    if (has_winning_line()) return false;
    return placed_count == ROWS * COLS;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int /*sym*/) const {
    std::vector<bgf::Move<int>> moves;
    if (has_winning_line()) return moves;

    bool odd_turn = (placed_count % 2 == 0);
    std::vector<int> pool = odd_turn
        ? std::vector<int>{1, 3, 5, 7, 9}
        : std::vector<int>{2, 4, 6, 8};

    for (int num : pool) {
        if (used_numbers.count(num)) continue;
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (grid[r][c] == EMPTY) {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }
    return moves;
}

std::vector<std::vector<int>> NumericalBoard::get_display_matrix() const {
    std::vector<std::vector<int>> out(ROWS, std::vector<int>(COLS, EMPTY));
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            out[r][c] = grid[r][c];
        }
    }
    return out;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<int> NumericalBoard::get_available_numbers() const {
    bool odd_turn = (placed_count % 2 == 0);
    std::vector<int> pool = odd_turn
        ? std::vector<int>{1, 3, 5, 7, 9}
        : std::vector<int>{2, 4, 6, 8};

    std::vector<int> avail;
    for (int n : pool) {
        if (!used_numbers.count(n)) {
            avail.push_back(n);
        }
    }
    return avail;
}


bgf::Move<int> NumericalConsoleUI::get_human_move(bgf::Player<int>& player) {
    int r = 0, c = 0, num = 0;
    std::ostringstream oss;
    oss << player.get_name() << " - Enter row (0-2), col (0-2), and unused number: ";
    this->display_message(oss.str());
    std::cin >> r >> c >> num;
    return bgf::Move<int>(r, c, num);
}
