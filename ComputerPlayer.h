#pragma once
#include <random>
#include "Player.h"
 
// ComputerPlayer: a simple computer-controlled player.
// Responsibility: bid from its point count (open with 13+, support partner
// with 6+, otherwise pass) and play a random legal card.
class ComputerPlayer : public Player {
public:
    ComputerPlayer(int seat, std::string name);
 
    Bid chooseBid(const Hand& hand, const Bid& currentBid) override;
    Card chooseCard(const Hand& hand, const Trick& trick,
                    std::optional<Suit> trump) override;
 
private:
    Strain longestSuit(const Hand& hand) const;
 
    std::mt19937 rng_;
};
 