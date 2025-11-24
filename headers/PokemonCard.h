#ifndef TP1CPP_POKEMONCARD_H
#define TP1CPP_POKEMONCARD_H

#include <string>
#include <vector>
#include <tuple>
#include "Card.h"
using namespace std;

class PokemonCard : public Card {
private:
    string pokemonType;
    string familyName;
    unsigned int evolutionLevel = 0;
    unsigned int maxHP = 0;
    unsigned int hp = 0;

    vector<tuple<unsigned int, unsigned int, string, unsigned int>> attackList;

public:
    PokemonCard(const string &name,
                const string &pokemonType,
                const string &familyName,
                unsigned int evolutionLevel,
                unsigned int maxHP,
                unsigned int energyCost1,
                const string &attack1Name,
                unsigned int damage1,
                unsigned int energyCost2,
                const string &attack2Name,
                unsigned int damage2);

    void attacks(const vector<tuple<unsigned int, unsigned int, string, unsigned int>> &newAttacks);

    unsigned int getHP() const { return hp; }
    unsigned int getMaxHP() const { return maxHP; }
    void setHP(unsigned int newHP) { hp = newHP; }

    const vector<tuple<unsigned int, unsigned int, string, unsigned int>> &
    getAttackList() const { return attackList; }

    void displayInfo() const override;
};

#endif // TP1CPP_POKEMONCARD_H
