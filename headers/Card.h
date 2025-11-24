#ifndef TP1CPP_CARD_H
#define TP1CPP_CARD_H
#include <string>
using namespace std;

class Card {
protected:
    string cardName;

public:
    Card() = default;
    explicit Card(const string &cardName);
    virtual ~Card() = default;

    const string &getCardName() const { return cardName; }

    virtual void displayInfo() const = 0;
};

#endif // TP1CPP_CARD_H
