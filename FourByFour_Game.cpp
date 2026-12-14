#include "FourByFour_Game.h"
#include <cmath>
#include <iostream>
#include <limits>

using namespace std;

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK)
{
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const bgf::Move<char> &move)
{
    if (!move.has_origin())
        return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK)
        return false;

    int dist = abs(from_x - to_x) + abs(from_y - to_y);
    if (dist != 1)
        return false;

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j <= 1; ++j)
        {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                return true;
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s)
                return true;
        }
    }

    for (int i = 0; i <= 1; ++i)
    {
        for (int j = 0; j <= 1; ++j)
        {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                return true;
            if (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char> &player) const
{
    return get_valid_moves(player.get_symbol()).empty() && !is_win(player);
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const
{
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (board[i][j] == symbol)
            {
                for (int d = 0; d < 4; ++d)
                {
                    int nx = i + dx[d];
                    int ny = j + dy[d];
                    if (in_bounds(nx, ny) && board[nx][ny] == BLANK)
                    {
                        moves.emplace_back(nx, ny, symbol, i, j);
                    }
                }
            }
        }
    }
    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players()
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

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int from_x, from_y, to_x, to_y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter from_x from_y to_x to_y (0 to 3): ";

    while (!(cin >> from_x >> from_y >> to_x >> to_y))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter 4 numbers (from_x from_y to_x to_y): ";
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
