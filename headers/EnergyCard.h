#ifndef TP1CPP_ENERGYCARD_H
#define TP1CPP_ENERGYCARD_H

#include <string>
#include "Card.h"
using namespace std;

class EnergyCard : public Card {
private:
    string energyType;

public:
    explicit EnergyCard(const string &energyType);

    const string &getEnergyType() const { return energyType; }

    void displayInfo() const override;
};

#endif // TP1CPP_ENERGYCARD_H
