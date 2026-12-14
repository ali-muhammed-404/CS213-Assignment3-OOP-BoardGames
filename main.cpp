#include <iostream>
#include <memory>
#include <limits>
#include "BoardGame_Framework.h"
#include "XO_Game.h"
// ---------OUR Games---------------- //
#include "InfinityXO_Game.h"
#include "XO5x5_Game.h"
#include "SUS_Game.h"
#include "Memory_Game.h"
#include "XO_word_Game.h"
#include "FourInARow_Game.h"
#include "Misere_Game.h"
#include "Numerical_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"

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
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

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

void play_misere()
{
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four()
{
    auto ui = make_shared<FourByFourConsoleUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid()
{
    auto ui = make_shared<PyramidConsoleUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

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
             << "5. X-O Word Game\n"
             << "6. Four in a Row (6x7)\n"
             << "7. SUS (3x3)\n"
             << "8. Misere Tic-Tac-Toe\n"
             << "9. Numerical Tic-Tac-Toe\n"
             << "10. 4x4 Tic-Tac-Toe\n"
             << "11. Pyramid Tic-Tac-Toe\n"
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
            play_xo_word();
            break;
        case 6:
            play_four_in_a_row();
            break;
        case 7:
            play_sus();
            break;
        case 8:
            play_misere();
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_four_by_four();
            break;
        case 11:
            play_pyramid();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
