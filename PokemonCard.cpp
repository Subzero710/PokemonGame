#include "headers/PokemonCard.h"
#include <iostream>

using namespace std;

PokemonCard::PokemonCard(const string &name,
                         const string &pokemonType,
                         const string &familyName,
                         unsigned int evolutionLevel,
                         unsigned int maxHP,
                         unsigned int energyCost1,
                         const string &attack1Name,
                         unsigned int damage1,
                         unsigned int energyCost2,
                         const string &attack2Name,
                         unsigned int damage2)
        : Card(name),
          pokemonType(pokemonType),
          familyName(familyName),
          evolutionLevel(evolutionLevel),
          maxHP(maxHP),
          hp(maxHP)
{
    attackList.push_back(
            std::make_tuple(energyCost1, 0u, attack1Name, damage1)
    );
    attackList.push_back(
            std::make_tuple(energyCost2, 0u, attack2Name, damage2)
    );
}

void PokemonCard::attacks(
        const vector<tuple<unsigned int, unsigned int, string, unsigned int>> &newAttacks
) {
    attackList = newAttacks;
}

void PokemonCard::displayInfo() const {
    cout << "Pokemon Card Name: " << cardName
         << ", Type: " << pokemonType
         << ", Evolution Level: " << evolutionLevel
         << " of the family \"" << familyName
         << "\", HP: " << hp << endl;

    cout << "Attacks:" << endl;

    for (unsigned int i = 0; i < attackList.size(); ++i) {
        unsigned int cost;
        unsigned int currentEnergy;
        string desc;
        unsigned int damage;
        tie(cost, currentEnergy, desc, damage) = attackList[i];

        cout << "Attack #" << i << ":" << endl;
        cout << "Attack cost: " << cost << endl;
        cout << "Attack current energy storage: " << currentEnergy << endl;
        cout << "Attack description: " << desc << endl;
        cout << "Attack damage: " << damage << endl;
    }
}
