#include "headers/Player.h"
#include <iostream>

using namespace std;

Player::Player(const string &name)
    : playerName(name) {
}

const string &Player::getName() const {
    return playerName;
}

const vector<Card*> &Player::getBenchCards() const {
    return benchCards;
}

const vector<PokemonCard*> &Player::getActionCards() const {
    return actionCards;
}

void Player::addCardToBench(Card *card) {
    if (card != nullptr) {
        benchCards.push_back(card);
    }
}

void Player::displayBench() const {
    cout << "Bench cards for Player " << playerName << ":" << endl;
    for (unsigned int i = 0; i < benchCards.size(); ++i) {
        if (benchCards[i] != nullptr) {
            benchCards[i]->displayInfo();
        }
    }
}

void Player::displayAction() const {
    cout << "Action cards for Player " << playerName << ":" << endl;
    for (unsigned int i = 0; i < actionCards.size(); ++i) {
        if (actionCards[i] != nullptr) {
            actionCards[i]->displayInfo();
        }
    }
}

void Player::activatePokemonCard(unsigned int benchIndex) {
    if (benchIndex >= benchCards.size()) {
        return;
    }

    Card *basePtr = benchCards[benchIndex];
    auto *pokemon = dynamic_cast<PokemonCard*>(basePtr);
    if (pokemon == nullptr) {
        return;
    }

    cout << playerName << " is activating a Pokemon Card: "
         << pokemon->getCardName() << endl;

    actionCards.push_back(pokemon);
    benchCards.erase(benchCards.begin() + benchIndex);
}

void Player::attachEnergyCard(unsigned int energyIndexOnBench,
                              unsigned int activePokemonIndex) {
    if (energyIndexOnBench >= benchCards.size() ||
        activePokemonIndex >= actionCards.size()) {
        return;
        }

    Card *basePtr = benchCards[energyIndexOnBench];
    auto *energy = dynamic_cast<EnergyCard*>(basePtr);
    if (energy == nullptr) {
        return;
    }

    PokemonCard *pokemon = actionCards[activePokemonIndex];

    cout << playerName << " is attaching Energy Card of type "
         << energy->getEnergyType()
         << " to the Pokemon " << pokemon->getCardName() << endl;

    vector<tuple<unsigned int, unsigned int, string, unsigned int>> attacks =
        pokemon->getAttackList();

    for (unsigned int i = 0; i < attacks.size(); ++i) {
        unsigned int cost;
        unsigned int currentEnergy;
        string desc;
        unsigned int damage;
        tie(cost, currentEnergy, desc, damage) = attacks[i];

        currentEnergy++;

        attacks[i] = make_tuple(cost, currentEnergy, desc, damage);
    }

    pokemon->attacks(attacks);

    delete energy;
    benchCards.erase(benchCards.begin() + energyIndexOnBench);
}


void Player::attack(unsigned int attackerIndex,
                    unsigned int defenderIndex,
                    Player &opponent,
                    unsigned int attackIndex) {
    if (attackerIndex >= actionCards.size() ||
        defenderIndex >= opponent.actionCards.size()) {
        return;
        }

    PokemonCard *attacker = actionCards[attackerIndex];
    PokemonCard *defender = opponent.actionCards[defenderIndex];

    const vector<tuple<unsigned int, unsigned int, string, unsigned int>> &attacks =
        attacker->getAttackList();

    if (attackIndex >= attacks.size()) {
        return;
    }

    unsigned int cost;
    unsigned int currentEnergy;
    string desc;
    unsigned int damage;
    tie(cost, currentEnergy, desc, damage) = attacks[attackIndex];

    if (currentEnergy < cost) {
        cout << "Not enough energy to use this attack." << endl;
        return;
    }

    string attackerName = attacker->getCardName();
    string defenderName = defender->getCardName();
    string opponentName = opponent.getName();

    cout << attackerName << "->" << playerName
         << " attacking " << opponentName << "'s Pokemon "
         << defenderName << " with the Pokemon "
         << attackerName << " with its attack: "
         << desc << endl;

    cout << "Reducing " << damage
         << " from " << opponentName << "'s Pokemon's HP" << endl;

    unsigned int defenderHP = defender->getHP();
    if (damage >= defenderHP) {
        defender->setHP(0);
    } else {
        defender->setHP(defenderHP - damage);
        cout << "Pokemon " << defenderName << " is still alive" << endl;
    }
}

void Player::useTrainer(unsigned int trainerIndexOnBench) {
    if (trainerIndexOnBench >= benchCards.size()) {
        return;
    }

    Card *basePtr = benchCards[trainerIndexOnBench];
    auto *trainer = dynamic_cast<TrainerCard*>(basePtr);
    if (trainer == nullptr) {
        return;
    }

    cout << playerName << " is using the Trainer Card to \""
         << trainer->getEffect() << "\"" << endl;

    for (PokemonCard *target : actionCards) {
        if (target != nullptr) {
            target->setHP(target->getMaxHP());
        }
    }

    delete trainer;
    benchCards.erase(benchCards.begin() + trainerIndexOnBench);
}


Player::~Player() {
    for (Card *card : benchCards) {
        delete card;
    }
    for (PokemonCard *poke : actionCards) {
        delete poke;
    }
}
