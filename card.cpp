#include "Card.h"

// Constructor
Card::Card(Suit suit, Rank rank)
    : suit_(suit), rank_(rank) {}

int Card::highCardPoints() const {
    if (rank_ == Rank::Ace){
        return 4;
    }
    if (rank_ == Rank::King){
        return 3;
    }
    if (rank_ == Rank::Queen){
        return 2;
    }
    if (rank_ == Rank::Jack){
        return 1;
    } else {
        return 0;
    }
}
