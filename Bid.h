#pragma once
#include <string>

enum class Strain { Clubs, Diamonds, Hearts, Spades, NoTrump };   // low to high

// Bid: one call in the auction, either a pass or a level (1-7) plus a strain.
// Responsibility: hold the bid, compare it to another bid, and say how many
// tricks it promises. The final non-pass bid of an auction is the contract.
class Bid {
public:
    Bid();                                  // a pass
    Bid(int level, Strain strain);

    bool isPass() const;
    int level() const;
    Strain strain() const;

    bool beats(const Bid& other) const;     // higher level, or same level + higher strain
    int tricksNeeded() const;               // 6 + level
    std::string toString() const;           // e.g. "3NT" or "Pass"

private:
    int level_;
    Strain strain_;
    bool pass_;
};