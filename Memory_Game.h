#include "BoardGame_Framework.h"

class MemoryBoard : public bgf::Board<char>
{
private:
public:
    MemoryBoard();
    bool update_board(const bgf::Move<char> &move) override;                  // update the board with the given move
    bool is_win(const bgf::Player<char> &player) const override;              // check if the player has won the game
    bool is_draw(const bgf::Player<char> &player) const override;             // check if the game is a draw
    std::vector<std::vector<char>> get_display_matrix() const override;       // override to hide cells on screen while keeping board intact
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // return all currently available moves
};

class MemorySmartPlayer : public bgf::Player<char>
{
public:
    MemorySmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char>
{
private:
public:
    MemoryConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;              // prepare players for the game
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override; // get the move from the human player
};