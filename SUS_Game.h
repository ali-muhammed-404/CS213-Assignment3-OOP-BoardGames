#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int s_score;
    int u_score;

    int count_sus_sequences() const;

public:
    SUSBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_s_score() const { return s_score; }
    int get_u_score() const { return u_score; }
};

class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

class SUSSmartAIPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const
    {
        return (symbol == 'S') ? 'U' : 'S';
    }

    int count_sus_on_grid(const char grid[3][3]) const;

public:
    SUSSmartAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};