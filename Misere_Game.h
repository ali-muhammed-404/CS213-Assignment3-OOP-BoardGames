#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <string>

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr int ROWS = 3;
    static constexpr int COLS = 3;
    static constexpr char EMPTY = '.';

    std::array<std::array<char, COLS>, ROWS> grid{};
    int moves_count = 0;

    bool has_three_in_row(char sym) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_lose(char sym) const override;
    bool is_win(char sym) const override;
    bool is_draw() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char sym) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char ai_sym;
    char human_sym;

    int minimax(MisereBoard& board, int depth, bool is_max, int alpha, int beta);

public:
    MisereMinimaxPlayer(const std::string& name, char symbol);
    bgf::Move<char> choose_move() override;
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    bgf::Move<char> get_human_move(bgf::Player<char>& player) override;
};
