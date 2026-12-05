#include "Memory_Game.h"

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, ' ')
{
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const
{
    std::vector<std::vector<char>> display = board; // copy the actual board to a new display matrix (so we can hide the symbols from the players)

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (display[i][j] != ' ')
            { // (" != " means = not equal ) Don't forget
                display[i][j] = '#';
            }
        }
    }

    return display;
}

bool MemoryBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ')
    {
        return false; // check if the player is trying to place a symbol in an already occupied cell and if player is trying to place a symbol outside the board
    }
    board[x][y] = move.get_symbol(); // store the symbol in the board (the actual board) and not in the display matrix

    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol))
        { // check if the player has won the game by having 3 symbols in a row
            return true;
        }
        if ((board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol))
        { // check if the player has won the game by having 3 symbols in a column
            return true;
        }
    }

    // Check main-diagonal and anti-diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
    { // check if the player has won the game by having 3 symbols in a diagonal
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
    { // check if the player has won the game by having 3 symbols in a diagonal
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char> &player) const
{
    if (is_win(player))
    {
        return false; // If the player has won, it's not a draw
    }
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == ' ')
            { // If there's at least one empty cell, it's not a draw
                return false;
            }
        }
    }
    return true; // If the board is full and no player has won, it's a draw
}

// ==================== MemoryConsoleUI ====================
MemoryConsoleUI::MemoryConsoleUI() {}
std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players()
{

    // ask the user for player names and types, and create the players accordingly
    std::string player1_name = prompt_player_name("Player 1 (x)");
    bgf::PlayerType player1_type = prompt_player_type("Player 1 (x)");

    std::string player2_name = prompt_player_name("Player 2 (o)");
    bgf::PlayerType player2_type = prompt_player_type("Player 2 (o)");

    // ==================== Create Players ====================
    std::shared_ptr<bgf::Player<char>> p1; // create the first player with symbol 'X'
    if (player1_type == bgf::PlayerType::RANDOM)
    {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(player1_name, 'X');
    }
    else if (player1_type == bgf::PlayerType::AI)
    {
        p1 = std::make_shared<MemorySmartPlayer>(player1_name, 'X');
    }
    else
    {
        p1 = std::make_shared<bgf::Player<char>>(player1_name, 'X', player1_type);
    }

    std::shared_ptr<bgf::Player<char>> p2; // create the second player with symbol 'O'
    if (player2_type == bgf::PlayerType::RANDOM)
    {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(player2_name, 'O');
    }
    else if (player2_type == bgf::PlayerType::AI)
    {
        p2 = std::make_shared<MemorySmartPlayer>(player2_name, 'O');
    }
    else
    {
        p2 = std::make_shared<bgf::Player<char>>(player2_name, 'O', player2_type);
    }
    return {p1, p2}; // return the players as an array
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== smart player ====================
MemorySmartPlayer::MemorySmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> MemorySmartPlayer::choose_move()
{
    const bgf::Board<char> *b = get_board_ptr(); // see the board that the player is playing on (the actual board, not the display matrix and not edit the board)
    if (!b)
        return std::nullopt; // if the player is not assigned to a board, return no move (to avoid the crash)

    std::vector<bgf::Move<char>> valid_moves = b->get_valid_moves(this->symbol); // get all the valid moves for the player
    if (valid_moves.empty())
        return std::nullopt; // if there are no valid moves

    char opponent_symbol = (this->symbol == 'X') ? 'O' : 'X'; // get the other_player's symbol (if the player is 'X', the AI is 'O', and vice versa)
    const auto &grid = b->get_board_matrix();                 // get the actual board (not the display matrix) to check for the AI's symbols (to find the best move for the AI)

    // ==================== Check for Winning Move ====================
    // Simple helper function to check if placing sym at (r, c) wins
    auto wins_with = [&](int r, int c, char sym) // make a lambda function to check if the player can win with this move (the AI or the other player) by checking all the rows, columns, and diagonals for 3 in a row of the same symbol (the symbol of the player that is trying to win the game)
    {
        // Copy the board into a simple 3x3 array
        char temp[3][3];
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                temp[i][j] = grid[i][j];
            }
        }

        // Place the symbol in the test cell
        temp[r][c] = sym; // we try to place the symbol in the cell (r, c) and check if it wins the game for the player (the AI or the other player) by checking all the rows, columns, and diagonals for 3 in a row of the same symbol (the symbol of the player that is trying to win the game)

        // Check all 3 rows and 3 columns
        for (int i = 0; i < 3; i++)
        {
            if (temp[i][0] == sym && temp[i][1] == sym && temp[i][2] == sym)
                return true;
            if (temp[0][i] == sym && temp[1][i] == sym && temp[2][i] == sym)
                return true;
        }

        // Check the two diagonals
        if (temp[0][0] == sym && temp[1][1] == sym && temp[2][2] == sym)
            return true;
        if (temp[0][2] == sym && temp[1][1] == sym && temp[2][0] == sym)
            return true;

        return false;
    };
    for (const auto &m : valid_moves)
    {
        if (wins_with(m.get_x(), m.get_y(), this->symbol))
        {
            return m; // if the AI can win with this move, return it
        }
    }

    for (const auto &m : valid_moves)
    {
        if (wins_with(m.get_x(), m.get_y(), opponent_symbol))
        {
            return m; // if the AI can win with the next move, return it to block the opponent
        }
    }
    for (const auto &m : valid_moves)
    { // check all the valid moves to see if the center cell is available, if it is, return it
        if (m.get_x() == 1 && m.get_y() == 1)
        { // if the center cell is available, return it(because it is the best move for the AI)
            return m;
        }
    }
    for (const auto &m : valid_moves)
    {
        int x = m.get_x();
        int y = m.get_y();
        if ((x == 0 || x == 2) && (y == 0 || y == 2))
        { // if the move is a corner cell(after checking win, block, and center), return it
            return m;
        }
    }
    return valid_moves.front(); // if no other move is available, return the first valid move (this should never happen because the AI should always have a valid move)
}

// ==================== Get Human Move =======================
std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int r = 0, c = 0;
    int attempts = 0;

    while (attempts < 3)
    {
        std::cout << "Enter row and col (0-2): ";
        if (std::cin >> r >> c)
        {
            if (r >= 0 && r < 3 && c >= 0 && c < 3)
            {
                return bgf::Move<char>(r, c, player.get_symbol());
            }
            std::cout << "Out of range (0-2).\n";
        }
        else
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Numbers only.\n";
        }
        attempts++;
    }

    return std::nullopt; // Return empty optional (no move) after 3 invalid attempts
}