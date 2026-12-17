#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Misere.h"
#include "Diamond.h"
#include "Pyramid.h"
#include "FiveByFive_Game.h"
#include "Word_Game-1.h"
#include "Infinity.h"
#include "Memory_Game.h"
#include "FourByFourXO_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "NumericalBoard.h"
#include <iostream>
#include <limits>
#include <memory>

template <typename BoardType, typename UIType>
void play_game() {
    auto board = std::make_shared<BoardType>();
    auto ui = std::make_shared<UIType>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical() {
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n========== FCAI BOARD GAMES =========="
                  << "\n 1. Classic XO (3x3)"
                  << "\n 2. Misere Tic-Tac-Toe"
                  << "\n 3. Diamond Tic-Tac-Toe"
                  << "\n 4. Pyramid Tic-Tac-Toe"
                  << "\n 5. Five-by-Five Tic-Tac-Toe"
                  << "\n 6. Word Tic-Tac-Toe"
                  << "\n 7. Infinity Tic-Tac-Toe"
                  << "\n 8. Memory Tic-Tac-Toe"
                  << "\n 9. Four-by-Four XO"
                  << "\n10. SUS"
                  << "\n11. Four in a Row"
                  << "\n12. Numerical Tic-Tac-Toe"
                  << "\n 0. Exit\nChoose a game: ";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        switch (choice) {
        case 0: std::cout << "Goodbye!\n"; return 0;
        case 1: play_game<XOBoard, XOConsoleUI>(); break;
        case 2: play_game<MisereBoard, MisereConsoleUI>(); break;
        case 3: play_game<DiamondBoard, DiamondConsoleUI>(); break;
        case 4: play_game<PyramidBoard, PyramidConsoleUI>(); break;
        case 5: play_game<FiveByFiveBoard, FiveByFiveUI>(); break;
        case 6: play_game<WordBoard, WordUI>(); break;
        case 7: play_game<InfinityBoard, InfinityUI>(); break;
        case 8: play_game<MemoryBoard, MemoryUI>(); break;
        case 9: play_game<FourByFourXOBoard, FourByFourXOConsoleUI>(); break;
        case 10: play_game<SUSBoard, SUSConsoleUI>(); break;
        case 11: play_game<FourInARowBoard, FourInARowConsoleUI>(); break;
        case 12: play_numerical(); break;
        default: std::cout << "Invalid choice. Choose 0-12.\n"; break;
        }
    }
}
