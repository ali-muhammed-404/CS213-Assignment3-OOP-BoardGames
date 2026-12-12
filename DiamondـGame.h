#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <utility>
#include <string>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr int SIZE = 5;
    static constexpr char EMPTY = '.';
    static constexpr char BLOCKED = '#';

    std::array<std::array<char, SIZE>, SIZE> grid{};
    int placed_count = 0;
    int valid_cells_count = 0;

    enum class Dir { HORIZ, VERT, DIAG_MAIN, DIAG_ANTI };

    struct LineInfo {
        int len;
        Dir dir;
        std::vector<std::pair<int, int>> cells;
    };

    std::vector<LineInfo> collect_lines(char sym) const;
    static int shared_cells_count(const LineInfo& a, const LineInfo& b);

public:
    static bool is_diamond_cell(int r, int c);

    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(char sym) const override;
    bool is_lose(char sym) const override;
    bool is_draw() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char sym) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    bgf::Move<char> get_human_move(bgf::Player<char>& player) override;
};

