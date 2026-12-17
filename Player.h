#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Bid.h"
#include "Card.h"
#include "Hand.h"
#include "Trick.h"

// Player: abstract base class for anyone at the table.
// Responsibility: know its seat and name, define the two decisions every
// player makes (what to bid, which card to play), and provide the
// follow-suit rule so subclasses only pick among legal cards.
// Seats: 0 = North, 1 = East, 2 = South, 3 = West. Partner = (seat + 2) % 4.
class Player {
public:
    Player(int seat, std::string name);
    virtual ~Player() = default;

    int seat() const;
    const std::string& name() const;

    // 'currentBid' is the highest bid so far (a pass if there is none).
    virtual Bid chooseBid(const Hand& hand, const Bid& currentBid) = 0;
    virtual Card chooseCard(const Hand& hand, const Trick& trick,
                            std::optional<Suit> trump) = 0;

protected:
    // Must follow the suit led if possible; otherwise any card is legal.
    static std::vector<Card> legalCards(const Hand& hand, const Trick& trick);

private:
    int seat_;
    std::string name_;
};