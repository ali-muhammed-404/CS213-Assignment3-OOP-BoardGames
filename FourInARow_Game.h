#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

class FourInARowBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';                                                          // Empty cell character
    bool check_direction(int r, int c, int direction_of_r, int direction_of_c, char sym) const; // Check 4 in a row along one direction

public:
    FourInARowBoard();                                                        // Initialize 6x7 board
    bool update_board(const bgf::Move<char> &move) override;                  // Drop piece into chosen column
    bool is_win(const bgf::Player<char> &player) const override;              // Check if player has 4 connected pieces
    bool is_draw(const bgf::Player<char> &player) const override;             // Check if board is full with no winner
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // Return non-full columns
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FourInARowConsoleUI();                                                                   // Set console cell width
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;              // Configure two players
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override; // Read human column input
};

class FourInARowSmartAIPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const // Return opponent's symbol ('O' or 'X')
    {
        if (symbol == 'X') // Opponent of 'X' is 'O'
            return 'O';
        else // Opponent of 'O' is 'X'
            return 'X';
    }

    bool can_win_next_move(const std::vector<std::vector<char>> &grid, int col, char sym) const; // Check if placing sym in col wins immediately

public:
    FourInARowSmartAIPlayer(std::string name, char symbol); // Pass name, symbol, and AI type to base class
    std::optional<bgf::Move<char>> choose_move() override;  // Choose best move using win, block, and center priority
};