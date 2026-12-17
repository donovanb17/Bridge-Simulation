#pragma once
#include <string>

enum class Suit { Clubs, Diamonds, Hearts, Spades };
enum class Rank { Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
                  Jack, Queen, King, Ace };

// Card: one playing card.
// Responsibility: hold a suit and rank, and know its high-card-point value.
class Card {
public:
    Card(Suit suit, Rank rank);

    Suit suit() const;
    Rank rank() const;
    int highCardPoints() const;     // A=4, K=3, Q=2, J=1, else 0
    std::string toString() const;   // e.g. "AS" for the Ace of Spades

private:
    Suit suit_;
    Rank rank_;
};