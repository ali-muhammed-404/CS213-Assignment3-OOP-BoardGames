#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include "XO5x5_Game.h"
#include <iostream>
using namespace std;
#include "Memory_Game.h"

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
void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory()
{
    // Create UI, memory board, and players for Memory Tic-Tac-Toe
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    // Run the game loop through the framework engine
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Memory Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";
int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. X-O (5x5)\n"
             << "3. InfinityX-O (3x3)\n"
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
            play_memory();
            break;
        case 2:
            play_xo5x5();
            break;
        case 3:
            play_infinityXO();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
/*
g++ main.cpp XO_Game.cpp XO5x5_Game.cpp InfinityXO_Game.cpp -o main && "d:\PythonProjects\C++\Assignments\Assignment3\CS213-Assignment3-OOP-BoardGames\"main

for random 5x5:             2 me 1 random 2
for random 3x3              3 me 1 random 2
*/