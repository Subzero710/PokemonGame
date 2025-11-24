#include "headers/EnergyCard.h"
#include <iostream>

using namespace std;

EnergyCard::EnergyCard(const string &energyType)
    : Card("Energy"),    // cardName hérité = "Energy"
      energyType(energyType)
{
}

void EnergyCard::displayInfo() const {
    cout << "Energy Card: " << cardName
         << " | Type: " << energyType << endl;
}
