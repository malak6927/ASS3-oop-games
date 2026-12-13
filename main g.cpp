#include "main g.h"

using namespace std;


// تشغيل لعبة Misere
void play_misere() {

    shared_ptr<MisereBoard> board =
        make_shared<MisereBoard>();

    shared_ptr<MisereConsoleUI> ui =
        make_shared<MisereConsoleUI>();

    array<shared_ptr<bgf::Player<char>>, 2> players =
        ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


// تشغيل لعبة Diamond
void play_diamond() {

    shared_ptr<DiamondBoard> board =
        make_shared<DiamondBoard>();

    shared_ptr<DiamondConsoleUI> ui =
        make_shared<DiamondConsoleUI>();

    array<shared_ptr<bgf::Player<char>>, 2> players =
        ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


// تشغيل لعبة Pyramid
void play_pyramid() {

    shared_ptr<PyramidBoard> board =
        make_shared<PyramidBoard>();

    shared_ptr<PyramidConsoleUI> ui =
        make_shared<PyramidConsoleUI>();

    array<shared_ptr<bgf::Player<char>>, 2> players =
        ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


// Main Menu
int main() {

    int choice;

    while (true) {

        cout << "\n===== BOARD GAMES MENU =====\n";

        cout << "1. Misere\n";
        cout << "2. Diamond\n";
        cout << "3. Pyramid\n";
        cout << "0. Exit\n";

        cout << "\nChoose a game: ";

        cin >> choice;

        if (cin.fail()) {

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input! Try again.\n";

            continue;
        }

        switch (choice) {

        case 1:
            play_misere();
            break;

        case 2:
            play_diamond();
            break;

        case 3:
            play_pyramid();
            break;

        case 0:
            cout << "Goodbye!\n";
            return 0;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}