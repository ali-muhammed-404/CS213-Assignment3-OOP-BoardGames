#include "XO_Word_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <stdexcept>
using namespace std;
// ==================== XOWordBoard ====================

XOWordBoard::XOWordBoard(const array<std::shared_ptr<bgf::Player<char>>, 2> &players)
    : bgf::Board<char>(3, 3, BLANK), players(players)
{
    load_dictionary();
}

bgf::Player<char> XOWordBoard::get_current_player_before_update() const
{
    return *players[(n_moves) % 2];
}
bgf::Player<char> XOWordBoard::get_current_player_after_update() const
{
    return *players[(n_moves + 1) % 2];
}
bool XOWordBoard::update_board(const bgf::Move<char> &move)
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
void XOWordBoard::load_dictionary()
{
    ifstream file("dic.txt");

    if (!file.is_open())
        throw runtime_error("Could not open the dictionary.");

    string word;

    while (file >> word)
        dictionary.push_back(word);
}

bool XOWordBoard::is_valid_word(const string &word) const
{
    return binary_search(dictionary.begin(), dictionary.end(), word);
}
bool XOWordBoard::isThere_valid_board_word() const
{

    string word;
    // Check rows
    int rows = get_rows();
    int columns = get_columns();
    for (int i = 0; i < rows; ++i)
    {
        word.clear();
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != BLANK)
                word += board[i][j];
        }
        if (word.length() == 3 && is_valid_word(word))
        {
            return true;
        }
    }
    // Check columns
    for (int j = 0; j < columns; ++j)
    {
        word.clear();
        for (int i = 0; i < rows; ++i)
        {
            if (board[i][j] != BLANK)
                word += board[i][j];
        }
        if (word.length() == 3 && is_valid_word(word))
        {
            return true;
        }
    }
    // Check diagonals
    // main diagonal
    word.clear();
    for (int i = 0; i < rows; ++i)
    {
        if (board[i][i] != BLANK)
            word += board[i][i];
    }
    if (word.length() == 3 && is_valid_word(word))
    {
        return true;
    }

    // other diagonal
    word.clear();
    for (int i = 0; i < rows; ++i)
    {
        if (board[i][columns - 1 - i] != BLANK)
            word += board[i][columns - 1 - i];
    }
    if (word.length() == 3 && is_valid_word(word))
    {
        return true;
    }

    return false;
}

bool XOWordBoard::undo_move(const bgf::Move<char> &move)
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

bool XOWordBoard::is_win(const bgf::Player<char> &player) const
{
    // probably needs adjustments
    if (player.get_name() != get_current_player_after_update().get_name())
        return false;

    return isThere_valid_board_word();
}

bool XOWordBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> XOWordBoard::clone() const
{
    return make_unique<XOWordBoard>(*this);
}

vector<bgf::Move<char>> XOWordBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    char letter;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                for (letter = 'A'; letter <= 'Z'; ++letter)
                {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

// ==================== XOWordMinimaxPlayer ====================

// XOWordMinimaxPlayer::XOWordMinimaxPlayer(string name, char symbol)
//     : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
// {
// }

// char XOWordMinimaxPlayer::opponent_symbol() const
// {
//     return (this->symbol == 'X') ? 'O' : 'X';
// }

// int XOWordMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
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
//             best_score = max(best_score, minimax(sim_board, depth + 1, false)); // best score for me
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
//             best_score = min(best_score, minimax(sim_board, depth + 1, true)); // best score for opponent
//             sim_board.undo_move(move);
//         }
//         return best_score;
//     } // the AI tries to make the best move while predicting the opponent to play their best move either!
// }

// optional<bgf::Move<char>> XOWordMinimaxPlayer::choose_move()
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

// ==================== XOWordConsoleUI ====================

XOWordConsoleUI::XOWordConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> XOWordConsoleUI::setup_players()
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
        //     return make_shared<XOWordMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

optional<bgf::Move<char>> XOWordConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    char letter;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 2) & the letter (A-Z): ";

    while (!(cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(letter))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2 and a letter (A-Z): ";
    }

    return bgf::Move<char>(x, y, toupper(letter));
}