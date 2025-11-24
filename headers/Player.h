#ifndef TP1CPP_PLAYER_H
#define TP1CPP_PLAYER_H

#include <string>
#include <vector>
#include "Card.h"
#include "PokemonCard.h"
#include "EnergyCard.h"
#include "TrainerCard.h"

using namespace std;

class Player {
private:
    string playerName;
    vector<Card*> benchCards;
    vector<PokemonCard*> actionCards;

public:
    explicit Player(const string &name);

    const string &getName() const;
    const vector<Card*> &getBenchCards() const;
    const vector<PokemonCard*> &getActionCards() const;

    void addCardToBench(Card *card);

    void displayBench() const;
    void displayAction() const;

    void activatePokemonCard(unsigned int benchIndex);

    void attachEnergyCard(unsigned int energyIndexOnBench,
                          unsigned int activePokemonIndex);

    void attack(unsigned int attackerIndex,
                unsigned int defenderIndex,
                Player &opponent,
                unsigned int attackIndex);

    void useTrainer(unsigned int trainerIndexOnBench);

    ~Player();
};

#endif //TP1CPP_PLAYER_H