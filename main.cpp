
#include <iostream>
#include "Card.h"
#include "Hand.h"
#include "Deck.h"
#include "Bid.h"
#include "Trick.h"
#include "Player.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "Scoreboard.h"
#include "Game.h"

using namespace std;
int main() {
    Card c1(Suit::Spades, Rank::Ace);
    Card c2(Suit::Hearts, Rank::King);
    Card c3(Suit::Clubs, Rank::Queen);
    Card c4(Suit::Diamonds, Rank::Jack);
    Card c5(Suit::Spades, Rank::Two);

    int total = c1.highCardPoints() + c2.highCardPoints()
              + c3.highCardPoints() + c4.highCardPoints()
              + c5.highCardPoints();

    cout << "Total points: " << total << endl;

    return 0;

}