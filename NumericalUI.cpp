#include "NumericalUI.h"
#include <iostream>

using namespace std;

void NumericalUI::display_board(const NumericalBoard& board) const {
    board.display();
}

void NumericalUI::display_turn(int player_id, const string& player_name) const {
    cout << "دور اللاعب " << player_id << " (" << player_name << ") - ";
    if (player_id == 1)
        cout << "الارقام المتاحة: الفردية (1, 3, 5, 7, 9)\n";
    else
        cout << "الارقام المتاحة: الزوجية (2, 4, 6, 8)\n";
}

NumericalMove NumericalUI::get_move() const {
    NumericalMove move;
    cout << "اختر الرقم: ";
    cin >> move.number;
    cout << "اختر الصف والعمود (من 0 الى 2، مثال: 1 1): ";
    cin >> move.row >> move.col;
    return move;
}

void NumericalUI::display_win(int player_id, const string& player_name) const {
    cout << "مبروك! اللاعب " << player_id << " (" << player_name << ") فاز!\n";
}

void NumericalUI::display_draw() const {
    cout << "انتهت اللعبة بالتعادل!\n";
}

void NumericalUI::display_invalid_move() const {
    cout << "حركة غير صالحة! حاول مرة تانية.\n";
}
