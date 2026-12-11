#include "SUS_Game.h"
#include <iostream>
#include <limits>
using namespace std;

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK), s_score(0), u_score(0)
{
}

// Count total S-U-S sequences across rows, columns, and both diagonals
int SUSBoard::count_sus_sequences() const
{
    int count = 0;

    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
        {
            ++count;
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
        {
            ++count;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
    {
        ++count;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
    {
        ++count;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    if (sym != 'S' && sym != 'U')
    {
        return false;
    }

    // Award points for any new S-U-S sequences created by this move
    int before_sus = count_sus_sequences();
    board[x][y] = sym;
    ++n_moves;
    int after_sus = count_sus_sequences();

    int gained = after_sus - before_sus;
    if (gained > 0)
    {
        if (sym == 'S')
        {
            s_score += gained;
        }
        else
        {
            u_score += gained;
        }
    }

    return true;
}

// Winner is determined once all 9 cells are filled
bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < rows * columns)
    {
        return false;
    }

    char s = player.get_symbol();
    if (s == 'S')
    {
        return s_score > u_score;
    }
    if (s == 'U')
    {
        return u_score > s_score;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < rows * columns)
    {
        return false;
    }
    return s_score == u_score;
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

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

// ==================== SUSSmartAIPlayer ====================

SUSSmartAIPlayer::SUSSmartAIPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
{
}

int SUSSmartAIPlayer::count_sus_on_grid(const char grid[3][3]) const
{
    int count = 0;

    for (int i = 0; i < 3; ++i)
    {
        if (grid[i][0] == 'S' && grid[i][1] == 'U' && grid[i][2] == 'S')
        {
            ++count;
        }
        if (grid[0][i] == 'S' && grid[1][i] == 'U' && grid[2][i] == 'S')
        {
            ++count;
        }
    }

    if (grid[0][0] == 'S' && grid[1][1] == 'U' && grid[2][2] == 'S')
    {
        ++count;
    }
    if (grid[0][2] == 'S' && grid[1][1] == 'U' && grid[2][0] == 'S')
    {
        ++count;
    }

    return count;
}

optional<bgf::Move<char>> SUSSmartAIPlayer::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return nullopt;

    vector<vector<char>> matrix = board->get_board_matrix();
    if (matrix.size() < 3 || matrix[0].size() < 3)
        return nullopt;

    char grid[3][3];
    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            grid[r][c] = matrix[r][c];
        }
    }

    char opp = opponent_symbol();
    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            if (grid[r][c] != ' ')
                continue;

            // Simulate AI move and check immediate S-U-S points gained
            int before_ai = count_sus_on_grid(grid);
            grid[r][c] = this->symbol;
            int gain_now = count_sus_on_grid(grid) - before_ai;

            // Check the highest S-U-S gain the opponent could make right after this move
            int max_opp_gain = 0;
            for (int r2 = 0; r2 < 3; ++r2)
            {
                for (int c2 = 0; c2 < 3; ++c2)
                {
                    if (grid[r2][c2] != ' ')
                        continue;

                    int opp_before = count_sus_on_grid(grid);
                    grid[r2][c2] = opp;
                    int opp_gain = count_sus_on_grid(grid) - opp_before;
                    grid[r2][c2] = ' ';

                    if (opp_gain > max_opp_gain)
                    {
                        max_opp_gain = opp_gain;
                    }
                }
            }

            grid[r][c] = ' ';

            // Small tie-breaker favoring center and corners
            int positional = 0;
            if (r == 1 && c == 1)
                positional = 2;
            else if ((r == 0 || r == 2) && (c == 0 || c == 2))
                positional = 1;

            int score = gain_now * 100 - max_opp_gain * 50 + positional;
            if (score > best_score)
            {
                best_score = score;
                best_move = bgf::Move<char>(r, c, this->symbol);
            }
        }
    }

    return best_move;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    auto create_player = [this](const string &label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<SUSSmartAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')};
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}