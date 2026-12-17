#pragma once
#include <vector>
#include "Card.h"

// Hand: the cards one player is holding (up to 13).
// Responsibility: store cards, remove them when played, and answer simple
// questions about them (do I have this suit? how many points?).
class Hand {
public:
    void addCard(const Card& card);
    void removeCard(const Card& card);

    bool hasSuit(Suit suit) const;
    std::vector<Card> cardsOfSuit(Suit suit) const;
    int highCardPoints() const;
    int size() const;
    void sort();                                   // by suit, then rank
    const std::vector<Card>& cards() const;

private:
    std::vector<Card> cards_;
};