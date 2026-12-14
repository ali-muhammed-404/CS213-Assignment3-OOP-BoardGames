#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <optional>
#include <utility>
#include <string>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = '.';
    static constexpr char BLOCKED = '#';
    int valid_cells_count = 0;

    enum class Dir { HORIZ, VERT, DIAG_MAIN, DIAG_ANTI };

    struct LineInfo {
        int len;
        Dir dir;
        std::vector<std::pair<int, int>> cells;
    };

    std::vector<LineInfo> collect_lines(char sym) const;
    static int shared_cells_count(const LineInfo& a, const LineInfo& b);
    bool check_win_symbol(char sym) const;

public:
    static bool is_diamond_cell(int r, int c);

    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    char ai_sym;
    char opp_sym;
    int max_depth;

    int evaluate_board(const DiamondBoard& b) const;
    int minimax(DiamondBoard& b, int depth, bool is_max, int alpha, int beta);

public:
    DiamondMinimaxPlayer(const std::string& name, char symbol, int depth = 3);
    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI(int width = 3);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

