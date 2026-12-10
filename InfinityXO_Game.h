#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <deque>
#include <stack>

using namespace std;
class InfinityXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    deque<bgf::Move<char>> PREV_MOVES;    // saves 6 moves
    stack<optional<bgf::Move<char>>> EVICTED_MOVES; // one entry per update; nullopt means no eviction

public:
    InfinityXOBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool simple_undoMove(const bgf::Move<char> &move);
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityXOMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;
    static constexpr int MOVES_AHEAD = 9;

public:
    InfinityXOMinimaxPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class InfinityXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    InfinityXOConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};