#pragma once
#include <array>
#include <vector>
#include "Card.h"
#include "Hand.h"

// Deck: a standard 52-card deck.
// Responsibility: create the 52 cards, shuffle them, and deal four hands.
class Deck {
public:
    Deck();

    void shuffle();
    std::array<Hand, 4> deal();    // index = seat (0=North, 1=East, 2=South, 3=West)

private:
    std::vector<Card> cards_;
};
