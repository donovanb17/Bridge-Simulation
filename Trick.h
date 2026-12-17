#pragma once
#include <optional>
#include <utility>
#include <vector>
#include "Card.h"

// Trick: the (up to) four cards played in one round of play.
// Responsibility: record who played what, know the suit that was led, and
// decide who wins the trick given the trump suit.
class Trick {
public:
    explicit Trick(int leaderSeat);

    void addCard(int seat, const Card& card);
    bool isComplete() const;                          // four cards played
    std::optional<Suit> leadSuit() const;             // empty before the first card
    int winner(std::optional<Suit> trump) const;      // seat of the winner

    const std::vector<std::pair<int, Card>>& plays() const;   // (seat, card)

private:
    int leader_;
    std::vector<std::pair<int, Card>> plays_;
};