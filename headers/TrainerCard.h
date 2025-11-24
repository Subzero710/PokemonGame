#ifndef TP1CPP_TRAINERCARD_H
#define TP1CPP_TRAINERCARD_H

#include <string>
#include "Card.h"
using namespace std;

class TrainerCard : public Card {
private:
    string effect;

public:
    explicit TrainerCard(const string &name);

    TrainerCard(const string &name, const string &effect);

    const string &getEffect() const { return effect; }

    void displayInfo() const override;
};

#endif // TP1CPP_TRAINERCARD_H
