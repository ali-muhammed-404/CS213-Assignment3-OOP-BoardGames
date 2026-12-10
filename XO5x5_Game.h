#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;
class XO5x5Board : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr int nSquares = 3;

    array<int, 2> scanBoard(const bgf::Player<char> &player) const;
    array<int, 2> topLeft_to_bottomRight(const bgf::Player<char> &player) const;
    array<int, 2> topRight_to_bottomLeft(const bgf::Player<char> &player) const;
    array<int, 2> vertically(const bgf::Player<char> &player) const;
    array<int, 2> horizontally(const bgf::Player<char> &player) const;

public:
    XO5x5Board();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// class XO5x5MinimaxPlayer : public bgf::Player<char>
// {
// private:
//     char opponent_symbol() const;
//     // int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;

// public:
//     // XO5x5MinimaxPlayer(string name, char symbol);

//     optional<bgf::Move<char>> choose_move() override;
// };

class XO5x5ConsoleUI : public bgf::ConsoleUI<char>
{
public:
    XO5x5ConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};