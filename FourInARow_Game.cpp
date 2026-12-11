<<<<<<< Updated upstream
// #include "FourInARow_Game.h"
// FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

// bool FourInARowBoard::update_board(const bgf::Move<char> &move)
// {
//     int col = move.get_y();
//     char sym = move.get_symbol();

//     // Invalid column
//     if (col < 0 || col >= columns)
//     {
//         return false;
//     }
//     // valid column
//     for (int row = rows - 1; row >= 0; --row)
//     {
//         if (board[row][col] == ' ')
//         {
//             board[row][col] = symbol_of_player;
//             ++number_of_moves;
//             return true;
//         }
//     }
//     return false; // Column is full
// }

// bool FourInARowBoard::check_direction(int r, int c, int direction_of_r, int direction_of_ c, char sym) const
// {
//     for (int i = 0; i < 4; ++i)
//     {
//         int new_r = r + i * direction_of_r;
//         int new_c = c + i * direction_of_c;
//         if (new_r < 0 || new_r >= rows || new_c < 0 || new_c >= columns || board[new_r][new_c] != sym)
//         {
//             return false;
//         }
//     }
//     return true;
// }

// bool FourInARowBoard::is_win(const bgf::Player<char> &player) const
// {
//     char symbol = player.get_symbol();
//     for (int r = 0; r < rows; ++r)
//     {
//         for (int c = 0; c < columns; ++c)
//         {
//             if (board[r][c] == symbol)
//             {

//                 if (check_direction(r, c, 0, 1, symbol) || // Horizontal
//                     check_direction(r, c, 1, 0, symbol) || // Vertical
//                     check_direction(r, c, 1, 1, symbol) || // Diagonal down-right
//                     check_direction(r, c, 1, -1, symbol))  // Diagonal down-left
//                 {
//                     return true;
//                 }
//             }
//         }
//     }
//     return false;
// }

// bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const
// {
//     return number_of_moves >= rows * columns && !is_win(player);
// }

// bool FourInARowBoard::is_lose(const bgf::Player<char> &player) const
// {
//     return false; // the lose happens when the other player wins, so we don't need to check for it here
// }

// bool FourInARowBoard::game_is_over(const bgf::Player<char> &player) const
// {                                             // No move is possible (Game is ended)
//     return is_win(player) || is_draw(player); // no need to check for lose, as it is implied by the other player's win
// }

// FourInARowBoard::get_valid_moves(char symbol) const
// { // "get valid moves" means "get the columns that are not full"
//     std::vector<bgf::Move<char>> valid_moves;
//     for (int col = 0; col < columns; ++col)
//     {

//         if (board[0][col] == ' ')
//         {                                             // if column is not full?
//             valid_moves.emplace_back(0, col, symbol); // "emplace_back" add this col to valid move
//         }
//     }
//     return valid_moves;
// }

// // ==================== FourInARowConsoleUI ====================
// FourInARowConsoleUI::FourInARowConsoleUI()
//     : bgf::ConsoleUI<char>(7)
// { // create a cell of width 7 for the console UI (empty space for the board)
// }

// std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
// {                                                              // Setup players for the game (ask for their names and types)
//     std::array<std::shared_ptr<bgf::Player<char>>, 2> players; // Array to hold the two players )

//     std::string names[2];     // Array to hold player names
//     bgf::PlayerType types[2]; // Array to hold player types (Human, Random Computer, Smart AI)
//     char symbols[2] = {'X', 'O'};
//     std::string labels[2] = {"Player 1", "Player 2"};

//     for (int i = 0; i < 2; ++i)
//     {
//         names[i] = prompt_player_name(labels[i]);
//         types[i] = prompt_player_type(labels[i]);
//     } // Loop to ask the user for player names and types

//     if (types[0] == bgf::PlayerType::RANDOM)
//     {
//         players[0] = std::make_shared<bgf::RandomPlayer<char>>(names[0], symbols[0]);
//     } // If Player 1 is a Random Computer, create a RandomPlayer object
//     else
//     {
//         players[0] = std::make_shared<bgf::Player<char>>(names[0], symbols[0], bgf::PlayerType::HUMAN);
//     } // If Player 1 is a Human, create a Player object

//     return players; // Return the array of players
// }

// // optional: get_human_move implementation for FourInARowConsoleUI (امسح ده لما اجي اعمل باقي الكود)
=======
#include "FourInARow_Game.h"

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {} // Initialize 6 rows by 7 columns board with BLANK cells

bool FourInARowBoard::update_board(const bgf::Move<char> &move)
{
    int col = move.get_y();       // Target column index
    char sym = move.get_symbol(); // Player symbol to drop

    if (col < 0 || col >= columns) // Check if column index is valid
    {
        return false; // Reject out-of-range column
    }

    for (int row = rows - 1; row >= 0; --row) // Search from bottom row upwards
    {
        if (board[row][col] == BLANK) // Find lowest empty cell in this column
        {
            board[row][col] = sym; // Place player symbol
            ++n_moves;             // Increment total moves played
            return true;           // Move applied successfully
        }
    }

    return false; // Column is completely full
}

bool FourInARowBoard::check_direction(int r, int c, int direction_of_r, int direction_of_c, char sym) const
{
    for (int i = 0; i < 4; ++i) // Check four consecutive cells along one direction
    {
        int new_r = r + i * direction_of_r;                                                            // Row coordinate at step i
        int new_c = c + i * direction_of_c;                                                            // Column coordinate at step i
        if (new_r < 0 || new_r >= rows || new_c < 0 || new_c >= columns || board[new_r][new_c] != sym) // Out of bounds or non-matching symbol
        {
            return false; // Direction does not have four matching pieces
        }
    }

    return true; // Found four matching pieces in a row
}

bool FourInARowBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol(); // Player symbol to test for victory

    for (int r = 0; r < rows; ++r) // Loop over all rows
    {
        for (int c = 0; c < columns; ++c) // Loop over all columns
        {
            if (board[r][c] == symbol) // Start checking when matching piece is found
            {
                if (check_direction(r, c, 0, 1, symbol) || // Horizontal
                    check_direction(r, c, 1, 0, symbol) || // Vertical
                    check_direction(r, c, 1, 1, symbol) || // Diagonal down-right
                    check_direction(r, c, 1, -1, symbol))  // Diagonal down-left
                {
                    return true; // Player won
                }
            }
        }
    }

    return false; // No winning line found
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves >= rows * columns && !is_win(player); // Board is full and player has not won
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> valid_moves; // Store playable columns

    for (int col = 0; col < columns; ++col) // Check each column
    {
        if (board[0][col] == BLANK) // Top row empty means column has free space
        {
            valid_moves.emplace_back(0, col, symbol); // Add valid column move
        }
    }

    return valid_moves; // Return list of available moves
}

// ==================== FourInARowConsoleUI ====================
FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(7) // Set display width per cell in console UI
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players; // Array holding both players

    std::string names[2];                                     // Player names
    bgf::PlayerType types[2];                                 // Player types
    char symbols[2] = {'X', 'O'};                             // Player symbols
    std::string labels[2] = {"Player 1 (X)", "Player 2 (O)"}; // Prompt labels

    for (int i = 0; i < 2; ++i) // Setup player 1 and player 2
    {
        names[i] = prompt_player_name(labels[i]); // Read player name
        types[i] = prompt_player_type(labels[i]); // Read player type

        if (types[i] == bgf::PlayerType::RANDOM) // Random computer player
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(names[i], symbols[i]);
        }
        else if (types[i] == bgf::PlayerType::AI) // Smart AI player
        {
            players[i] = std::make_shared<FourInARowSmartAIPlayer>(names[i], symbols[i]);
        }
        else // Human player
        {
            players[i] = std::make_shared<bgf::Player<char>>(names[i], symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players; // Return configured players
}

// ==================== FourInARowSmartAIPlayer ====================
FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) // Initialize base Player with AI type
{
}

bool FourInARowSmartAIPlayer::can_win_next_move(const std::vector<std::vector<char>> &grid, int col, char sym) const
{
    int num_rows = 6; // Number of rows on board
    int num_cols = 7; // Number of columns on board

    if (col < 0 || col >= num_cols) // Validate column bounds
    {
        return false; // Invalid column
    }

    int target_row = -1;                          // Lowest empty row in target column
    for (int row = num_rows - 1; row >= 0; --row) // Scan upwards from bottom row
    {
        if (grid[row][col] == ' ') // Empty cell found
        {
            target_row = row; // Save target row
            break;            // Stop at lowest empty row
        }
    }

    if (target_row == -1) // Column has no free cells
    {
        return false; // Column is full
    }

    char temp_grid[6][7];              // Fixed-size 6x7 array to simulate move
    for (int r = 0; r < num_rows; ++r) // Copy rows into temporary array
    {
        for (int c = 0; c < num_cols; ++c) // Copy columns into temporary array
        {
            temp_grid[r][c] = grid[r][c]; // Copy cell character
        }
    }

    temp_grid[target_row][col] = sym; // Simulate dropping symbol in target row

    int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}}; // Horizontal, vertical, and two diagonal directions

    for (int d = 0; d < 4; ++d) // Check all four directions
    {
        int dr = dirs[d][0]; // Row step
        int dc = dirs[d][1]; // Column step
        int count = 1;       // Count newly placed piece

        for (int step = 1; step < 4; ++step) // Scan forward up to 3 cells
        {
            int nr = target_row + step * dr;                                                      // Next row index
            int nc = col + step * dc;                                                             // Next column index
            if (nr < 0 || nr >= num_rows || nc < 0 || nc >= num_cols || temp_grid[nr][nc] != sym) // Out of bounds or different symbol
            {
                break; // Stop forward scan
            }
            ++count; // Increment matching consecutive count
        }

        for (int step = 1; step < 4; ++step) // Scan backward up to 3 cells
        {
            int nr = target_row - step * dr;                                                      // Previous row index
            int nc = col - step * dc;                                                             // Previous column index
            if (nr < 0 || nr >= num_rows || nc < 0 || nc >= num_cols || temp_grid[nr][nc] != sym) // Out of bounds or different symbol
            {
                break; // Stop backward scan
            }
            ++count; // Increment matching consecutive count
        }

        if (count >= 4) // Four or more connected pieces formed
        {
            return true; // Winning move exists in this column
        }
    }

    return false; // No win formed by this move
}

std::optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move()
{
    if (this->boardPtr == nullptr) // Ensure board pointer is attached
    {
        return std::nullopt; // Cannot pick a move without board
    }

    std::vector<std::vector<char>> grid = this->boardPtr->get_board_matrix(); // Read current board state
    if (grid.size() < 6 || grid[0].size() < 7)                                // Check board dimensions
    {
        return std::nullopt; // Unexpected board size
    }

    char opp = opponent_symbol(); // Get opponent symbol ('O' or 'X')

    for (int col = 0; col < 7; ++col) // Priority 1: win immediately if possible
    {
        if (can_win_next_move(grid, col, this->symbol)) // Check if AI wins in col
        {
            return bgf::Move<char>(0, col, this->symbol); // Play winning move
        }
    }

    for (int col = 0; col < 7; ++col) // Priority 2: block opponent's immediate win
    {
        if (can_win_next_move(grid, col, opp)) // Check if opponent wins next turn in col
        {
            return bgf::Move<char>(0, col, this->symbol); // Block threat
        }
    }

    int preferred_cols[7] = {3, 2, 4, 1, 5, 0, 6}; // Priority 3: center-first column order
    for (int i = 0; i < 7; ++i)                    // Loop over preferred columns
    {
        int col = preferred_cols[i]; // Candidate column
        if (grid[0][col] == ' ')     // Check if column is not full
        {
            return bgf::Move<char>(0, col, this->symbol); // Play in best available column
        }
    }

    return std::nullopt; // No valid move available
}

// ==================== get_human_move ====================
std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int col; // Selected column index
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (column number): ";
    while (!(std::cin >> col) || col < 0 || col >= 7) // Validate column between 0 and 6
    {
        std::cin.clear();                                                   // Clear cin error state
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Invalid input. Please enter a column number between 0 and 6: ";
    }
    return bgf::Move<char>(0, col, player.get_symbol()); // Return move object
}
>>>>>>> Stashed changes
