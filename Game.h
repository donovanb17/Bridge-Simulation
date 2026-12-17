#pragma once
#include <array>
#include <memory>
#include "Bid.h"
#include "Deck.h"
#include "Hand.h"
#include "Player.h"
#include "Scoreboard.h"

// Game: runs the whole program.
// Responsibility: create the four players (you in South, computers
// elsewhere) and repeat deals until the user quits. For each deal it shuffles
// and deals, runs the auction, plays the 13 tricks, and updates the score.
class Game {
public:
    Game();

    void run();

private:
    void playDeal();
    bool runAuction(Bid& contract, int& declarer);     // false if everyone passed
    int playTricks(const Bid& contract, int declarer); // returns tricks won by declarer's side
    void showHand(const Hand& hand) const;
    void showScore() const;

    std::array<std::unique_ptr<Player>, 4> players_;   // index = seat
    std::array<Hand, 4> hands_;                         // index = seat
    Deck deck_;
    Scoreboard scoreboard_;
    int dealer_;
};