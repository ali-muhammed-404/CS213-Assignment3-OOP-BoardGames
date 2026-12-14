#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLOCKED)
{
    board[0][2] = BLANK;

    for (int j = 1; j <= 3; ++j)
        board[1][j] = BLANK;

    for (int j = 0; j < 5; ++j)
        board[2][j] = BLANK;
}

bool PyramidBoard::is_valid_pyramid_cell(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;
    if (x == 0 && y == 2)
        return true;
    if (x == 1 && y >= 1 && y <= 3)
        return true;
    if (x == 2 && y >= 0 && y <= 4)
        return true;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_valid_pyramid_cell(x, y) || board[x][y] != BLANK)
        return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s)
        return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    if (board[0][2] == s && board[1][3] == s && board[2][4] == s)
        return true;

    if (board[1][1] == s && board[1][2] == s && board[1][3] == s)
        return true;

    for (int j = 0; j <= 2; ++j)
    {
        if (board[2][j] == s && board[2][j + 1] == s && board[2][j + 2] == s)
            return true;
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players()
{
    auto create_player = [this](const string &label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        cout << "Choose " << label << " type:\n"
             << "1. Human\n"
             << "2. Random Computer\n> ";
        int choice = 1;
        while (!(cin >> choice) || (choice != 1 && choice != 2))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter row (0-2) and col (0-4): ";

    while (!(cin >> x >> y))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row and col: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
