#include "XO5x5_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace std;
// ==================== XO5x5Board ====================

XO5x5Board::XO5x5Board()
    : bgf::Board<char>(5, 5, BLANK)
{
}

bool XO5x5Board::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool XO5x5Board::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
// nSquares = 3
array<int, 2> XO5x5Board::topLeft_to_bottomRight(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    char o = ((s == 'X') ? 'O' : 'X');
    int player_points = 0;
    int opponent_points = 0;

    for (int row = 0; row < nSquares; ++row)
    {
        for (int i = 0; i < nSquares; ++i)
        {
            int counterForPlayer = 0;
            int counterForOpponent = 0;
            for (int j = i; j < i + nSquares; ++j)
            {
                if (board[i][j] == s)
                    counterForPlayer++;
                if (board[i][j] == o)
                    counterForOpponent++;
            }
            if (counterForPlayer == 3)
            {
                player_points++;
            }
            else if (counterForOpponent == 3)
            {
                opponent_points++;
            }
        }
    }
    return {player_points, opponent_points};
}
array<int, 2> XO5x5Board::topRight_to_bottomLeft(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    char o = ((s == 'X') ? 'O' : 'X');
    int player_points = 0;
    int opponent_points = 0;

    for (int row = 0; row < nSquares; ++row)
    {
        for (int column = 4; column > 4 - nSquares; --column)
        {
            int counterForPlayer = 0;
            int counterForOpponent = 0;
            for (int i = row, j = column;
                 i < row + nSquares && j > column - nSquares;
                 ++i, --j)
            {
                if (board[i][j] == s)
                    counterForPlayer++;
                if (board[i][j] == o)
                    counterForOpponent++;
            }
            if (counterForPlayer == 3)
            {
                player_points++;
            }
            else if (counterForOpponent == 3)
            {
                opponent_points++;
            }
        }
    }
    return {player_points, opponent_points};
}
array<int, 2> XO5x5Board::vertically(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    char o = ((s == 'X') ? 'O' : 'X');
    int player_points = 0;
    int opponent_points = 0;

    for (int column = 0; column < 5; ++column)
    {
        for (int i = 0; i < nSquares; ++i) // 2 times => // (X O (X) O X)
        {
            int counterForPlayer = 0;
            int counterForOpponent = 0;
            for (int j = i; j < i + nSquares; ++j)
            {
                if (board[j][column] == s)
                    counterForPlayer++;
                if (board[j][column] == o)
                    counterForOpponent++;
            }
            if (counterForPlayer == 3)
            {
                player_points++;
            }
            else if (counterForOpponent == 3)
            {
                opponent_points++;
            }
        }
    }
    return {player_points, opponent_points};
}
array<int, 2> XO5x5Board::horizontally(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    char o = ((s == 'X') ? 'O' : 'X');
    int player_points = 0;
    int opponent_points = 0;

    for (int row = 0; row < 5; ++row)
    {
        for (int i = 0; i < nSquares; ++i) // 2 times => // (X O (X) O X)
        {
            int counterForPlayer = 0;
            int counterForOpponent = 0;
            for (int j = i; j < i + nSquares; ++j)
            {
                if (board[row][j] == s)
                    counterForPlayer++;
                if (board[row][j] == o)
                    counterForOpponent++;
            }
            if (counterForPlayer == 3)
            {
                player_points++;
            }
            else if (counterForOpponent == 3)
            {
                opponent_points++;
            }
        }
    }
    return {player_points, opponent_points};
}
//----------------------------ScanBoard------------------------------//
array<int, 2> XO5x5Board::scanBoard(const bgf::Player<char> &player) const
{
    // Scan the board for winning combinations in all directions
    array<int, 2> topLeftBottomRight = topLeft_to_bottomRight(player);
    array<int, 2> topRightBottomLeft = topRight_to_bottomLeft(player);
    array<int, 2> vertical = vertically(player);
    array<int, 2> horizontal = horizontally(player);
    return {
        topLeftBottomRight[0] + topRightBottomLeft[0] + vertical[0] + horizontal[0],
        topLeftBottomRight[1] + topRightBottomLeft[1] + vertical[1] + horizontal[1]};
}

bool XO5x5Board::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 23)
        return false;

    array<int, 2> result = scanBoard(player);
    return (result[0] > result[1]);
}

bool XO5x5Board::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
        return false;

    array<int, 2> result = scanBoard(player);
    return (result[0] == result[1]);
}

unique_ptr<bgf::Board<char>> XO5x5Board::clone() const
{
    return make_unique<XO5x5Board>(*this);
}

vector<bgf::Move<char>> XO5x5Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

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

// ==================== XO5x5MinimaxPlayer ====================

// XO5x5MinimaxPlayer::XO5x5MinimaxPlayer(string name, char symbol)
//     : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
// {
// }

// char XO5x5MinimaxPlayer::opponent_symbol() const
// {
//     return (this->symbol == 'X') ? 'O' : 'X';
// }

// int XO5x5MinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
// {
//     bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
//     bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

//     if (sim_board.is_win(self_probe))
//         return 10 - depth;
//     if (sim_board.is_win(opp_probe))
//         return depth - 10;
//     if (sim_board.is_draw(self_probe))
//         return 0;

//     if (is_maximizing)
//     {
//         int best_score = numeric_limits<int>::min();
//         for (const auto &move : sim_board.get_valid_moves(this->symbol))
//         {
//             sim_board.update_board(move);
//             best_score = max(best_score, minimax(sim_board, depth + 1, false));
//             sim_board.undo_move(move);
//         }
//         return best_score;
//     }
//     else
//     {
//         int best_score = numeric_limits<int>::max();
//         for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
//         {
//             sim_board.update_board(move);
//             best_score = min(best_score, minimax(sim_board, depth + 1, true));
//             sim_board.undo_move(move);
//         }
//         return best_score;
//     }
// }

// optional<bgf::Move<char>> XO5x5MinimaxPlayer::choose_move()
// {
//     const bgf::Board<char> *board = this->get_board_ptr();
//     if (!board)
//         return nullopt;

//     unique_ptr<bgf::Board<char>> sim_board = board->clone();
//     if (!sim_board)
//         return nullopt;

//     vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
//     if (candidates.empty())
//         return nullopt;

//     int best_score = numeric_limits<int>::min();
//     optional<bgf::Move<char>> best_move = nullopt;

//     for (const auto &move : candidates)
//     {
//         sim_board->update_board(move);
//         int score = minimax(*sim_board, 0, false);
//         sim_board->undo_move(move);

//         if (score > best_score)
//         {
//             best_score = score;
//             best_move = move;
//         }
//     }

//     return best_move;
// }

// ==================== XO5x5ConsoleUI ====================

XO5x5ConsoleUI::XO5x5ConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> XO5x5ConsoleUI::setup_players()
{
    auto create_player = [this](const string &label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        // case bgf::PlayerType::AI:
        //  return make_shared<XO5x5MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

optional<bgf::Move<char>> XO5x5ConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}