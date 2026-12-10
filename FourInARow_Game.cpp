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
