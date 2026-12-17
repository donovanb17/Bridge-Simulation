# Bridge-Simulation
A console-based C++ simulation of rubber bridge, the four-player partnership card game. You play alongside and against computer-controlled players through the full game: dealing, bidding, card play, and scoring.
What Is Bridge?

Bridge is played by four players in two partnerships: North/South vs. East/West. Partners sit across from each other. A standard 52-card deck is dealt out completely, so each player gets 13 cards.

Each deal has three stages: bidding, play, and scoring.

Card ranking: A K Q J 10 9 8 7 6 5 4 3 2 (high to low)
Suit ranking (for bidding): Clubs < Diamonds < Hearts < Spades < No Trump

1. Bidding (the Auction)

Starting with the dealer and moving clockwise, each player makes a call:

Bid: a level (1-7) and a suit or No Trump, e.g. "3 Hearts". A bid is a promise to win at least 6 + level tricks.
Pass: make no bid.
Double: raise the stakes on the opponents' last bid.
Redouble: raise the stakes again on your own doubled bid.

Each bid must outrank the previous one (higher level, or same level with a higher suit). Bidding ends after three passes in a row following a bid. If all four players pass immediately, the deal is thrown in and redealt.

The final bid is the contract. The declarer is the player on the winning side who first named that suit. The declarer's partner is the dummy. The contract's suit becomes trump (or there is no trump if the contract is No Trump).

2. Play
The player to the declarer's left makes the opening lead.
The dummy's hand is laid face-up. The declarer plays both their own hand and the dummy's.
Each player plays one card per trick, clockwise.
You must follow suit if you can.
If you can't, you may play any card (including a trump).
The highest trump wins the trick. If no trump was played, the highest card of the led suit wins.
The trick winner leads the next trick. After 13 tricks, play ends.
3. Scoring

If the declarer's side wins enough tricks, the contract is made and they score points. If not, the defenders score penalty points for each missed trick.

Trick points (for tricks bid and made):

Suit	Points per trick (above 6)
Clubs, Diamonds	20
Hearts, Spades	30
No Trump	40 first, 30 after

Doubled = x2, redoubled = x4.

Bonuses: overtricks, making a doubled contract, small slam (12 tricks), grand slam (13 tricks), and winning the rubber.

Penalties: each undertrick scores points for the defenders; amounts increase when doubled or vulnerable.

Rubber Structure

A game is won by reaching 100 points from trick scores (partial scores carry over between deals). A rubber is won by the first side to win two games. A side that has won one game is vulnerable, meaning bigger bonuses and bigger penalties.

How the Program Works
Game Flow
Start a new rubber with you in the South seat and three computer players.
For each deal:
Shuffle and deal 13 cards to each player.
Run the auction: show your hand, prompt you for a call when it's your turn, and display each computer player's call.
Determine the contract, declarer, and dummy.
Run the play: after the opening lead, display the dummy, prompt you for a card when it's your turn (or when you control the dummy as declarer), and show each card played.
Announce the tricks won and score the deal.
Update the scoreboard, including part-scores, games won, and vulnerability.
Repeat until one side wins the rubber, then display the final result.
What the Player Sees
Their own hand, sorted by suit and rank
The bidding history
The current trick and the dummy's hand during play
A running scoreboard
Input

The player types commands at the console, for example:

Bidding: 1H, 3NT, pass, double, redouble
Playing: a card such as AS (Ace of Spades) or a number from the displayed hand

Illegal input (an invalid bid, failing to follow suit) is rejected with a message and the player is asked again.

Computer Players
Always make legal calls and plays.
Start with simple behavior (random legal moves), then improve to basic heuristics: bid based on high card points, follow suit sensibly, play high or low as appropriate.

## Note on the Rules

This README is only a **barebones overview** of bridge, written to explain how this program works. Bridge is a deep game with a lot of strategy, conventions, and special cases, and it takes real time to learn, so don't worry if it doesn't click right away.

For a thorough, beginner-friendly explanation of the rules, bidding, play, and scoring, see the American Contract Bridge League's guide:

**[Learn Bridge (ACBL)](https://www.acbl.org/learn_page/how-to-play-bridge/)**

If you'd rather learn by doing, an interactive tutorial is available at
**[World of Card Games](https://worldofcardgames.com/how-to-play-bridge)**.
