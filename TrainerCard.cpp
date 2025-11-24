#include "headers/TrainerCard.h"
#include <iostream>

using namespace std;

TrainerCard::TrainerCard(const string &name)
    : Card(name) {}

TrainerCard::TrainerCard(const string &name, const string &effect)
    : Card(name), effect(effect) {}

void TrainerCard::displayInfo() const {
    cout << "Trainer Card Name: " << cardName;
    if (!effect.empty()) {
        cout << ", Effect: " << effect;
    }
    cout << endl;
}
