#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include "XO5x5_Game.h"
#include "SUS_Game.h"
#include "Memory_Game.h"
#include "XO_word_Game.h"
#include <iostream>
#include <memory>
#include <limits>
#include "FourInARow_Game.h"

using namespace std;

void play_xo()
{
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_xo5x5()
{
    auto ui = make_shared<XO5x5ConsoleUI>();
    auto board = make_shared<XO5x5Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinityXO()
{
    auto ui = make_shared<InfinityXOConsoleUI>();
    auto board = make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory()
{
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_in_a_row()
{
    auto ui = make_shared<FourInARowConsoleUI>(); // Create Four-in-a-Row console UI
    auto board = make_shared<FourInARowBoard>();  // Create Four-in-a-Row board
    auto players = ui->setup_players();           // Setup two players (Human / Random / Smart AI)

    bgf::GameEngine<char> game(board, players, ui); // Initialize game engine
    game.run();                                     // Start game loop
}

// Run a full match of SUS using the shared BoardGame_Framework engine
void play_sus()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_xo_word()
{
    auto ui = make_shared<XOWordConsoleUI>();
    auto players = ui->setup_players();
    auto board = make_shared<XOWordBoard>(players);

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. X-O (5x5)\n"
             << "3. Infinity X-O (3x3)\n"
             << "4. Memory Tic-Tac-Toe\n"
<<<<<<< Updated upstream
             << "5. X-O Word Game\n"
=======
             << "5. Four in a Row (6x7)\n"
             << "6. SUS (3x3)\n"
>>>>>>> Stashed changes
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_xo();
            break;
        case 2:
            play_xo5x5();
            break;
        case 3:
            play_infinityXO();
            break;
        case 4:
            play_memory();
            break;
        case 5:
<<<<<<< Updated upstream
            play_xo_word();
=======
            play_four_in_a_row();
            break;
        case 6:
            play_sus();
>>>>>>> Stashed changes
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}