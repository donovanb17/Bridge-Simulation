#pragma once
#include "Player.h"
 
// HumanPlayer: a person typing at the console.
// Responsibility: show the hand, read a bid ("3NT", "pass") or a card
// ("AS"), and re-prompt until the input is valid and legal.
class HumanPlayer : public Player {
public:
    HumanPlayer(int seat, std::string name);
 
    Bid chooseBid(const Hand& hand, const Bid& currentBid) override;
    Card chooseCard(const Hand& hand, const Trick& trick,
                    std::optional<Suit> trump) override;
 
private:
    std::optional<Bid> parseBid(const std::string& text) const;
    std::optional<Card> parseCard(const std::string& text) const;
    void showHandStrength(const Hand& hand) const; 
};
 