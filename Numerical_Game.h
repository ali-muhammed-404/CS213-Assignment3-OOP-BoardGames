#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <set>
#include <string>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int ROWS = 3;
    static constexpr int COLS = 3;
    static constexpr int EMPTY = 0;
    static constexpr int TARGET_SUM = 15;

    std::array<std::array<int, COLS>, ROWS> grid{};
    std::set<int> used_numbers;
    int placed_count = 0;

    static bool is_odd_symbol(int val);
    static bool is_even_symbol(int val);

    bool line_sums_to_15(int a, int b, int c) const;
    bool has_winning_line() const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;

    bool is_win(int sym) const override;
    bool is_lose(int sym) const override;
    bool is_draw() const override;

    std::vector<bgf::Move<int>> get_valid_moves(int sym) const override;
    std::vector<std::vector<int>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<int>> clone() const override;

    std::vector<int> get_available_numbers() const;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    bgf::Move<int> get_human_move(bgf::Player<int>& player) override;
};
