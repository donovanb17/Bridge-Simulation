#include "HumanPlayer.h"
#include <iostream>

void HumanPlayer::showHandStrength(const Hand& hand) const {
    std::cout << "High Card Points: " << hand.highCardPoints() << std::endl;
} 