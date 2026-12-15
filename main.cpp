#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include "Memory-Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include <iostream>
#include "SUS_Game.h"   
#include "FourInARow.h"   
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Pyramid_Game.h"
#include "FourByFour_Game.h"

void play_SUS() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_in_a_row() {
    auto ui = std::make_shared<FourConsoleUI>();
    auto board = std::make_shared<FourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_misere() {
    auto ui = std::make_shared<MisereXOConsoleUI>();
    auto board = std::make_shared<MisereXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FiveByfive(){
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
   bgf::GameEngine<char> game(board, players, ui);
game.run();
}
    void play_Word(){
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
   bgf::GameEngine<char> game(board, players, ui);
game.run();
}
void play_FourByFour() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    }

void play_FiveByfive(){
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
   bgf::GameEngine<char> game(board, players, ui);
game.run();
}

    void play_Word(){
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
   bgf::GameEngine<char> game(board, players, ui);
game.run();
}

void play_Misere(){
    auto ui = std::make_shared<MisereXOConsoleUI>();
    auto board = std::make_shared<MisereXOBoard>();
    auto players = ui->setup_players();
   bgf::GameEngine<char> game(board, players, ui);
game.run();
}

void play_Diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_FourByFour() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    }

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "00. Classic X-O (3x3)\n"
            << "1. SUS Game (3x3)\n"
            << "2. Four in a Row (7x6)\n"
            << "3. Five By Five Game (5x5)\n"
            << "4. Word Game (3x3)\n"
            << "5. Misere X-O (3x3)\n"
            << "6. Diamond Game (7x7)\n"
            << "7. Four By Four Game (4x4)\n"
            << "8. Pyramid Game (3x3)\n"
            << "9. Numerical Game (3x3)\n"
            << "10. Memory X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 00:
            play_xo();
            break;
        case 1:
            play_SUS(); 
            break;   
        case 2:
            play_four_in_a_row();
            break;
        case 3:
            play_FiveByfive();
            break;
        case 4:
            play_Word();
            break;
        case 5:
            play_Misere();
            break;
        case 6:
            play_Diamond();
            break;
        case 7:
            play_FourByFour();
            break;
        case 8:
            play_Pyramid();
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_memory();
            break;    
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}

