#pragma once
#include <array>
#include "Bid.h"

// Scoreboard: the running score for the two partnerships.
// Responsibility: turn the result of a deal into points and keep each side's
// total. Side 0 = North/South, side 1 = East/West (side = seat % 2).
//
// Scoring: made contract = trick points (20 per trick in clubs/diamonds, 30 in
// hearts/spades, 40 then 30 in No Trump) + overtricks + bonus (300 for game,
// otherwise 50) + slam bonuses. Set contract = 50 per undertrick to defenders.
class Scoreboard {
public:
    Scoreboard();

    // Scores one finished deal and returns the points awarded.
    int recordDeal(const Bid& contract, int declarerSeat, int tricksWon);

    int score(int side) const;

private:
    int trickPoints(const Bid& contract) const;
    int pointsPerTrick(Strain strain) const;

    std::array<int, 2> totals_;
};