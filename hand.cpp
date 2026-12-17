#include "Hand.h"

int Hand::highCardPoints() const {
    int total = 0;

    for (const Card& card : cards_) {
        total += card.highCardPoints();
    }

    return total;
}
