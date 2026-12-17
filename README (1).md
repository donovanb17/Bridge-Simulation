# Bridge Simulator (C++)

A console-based simulation of **contract bridge**, a four-player partnership card game. You play one seat at the table against three computer-controlled players.

---

## What Is Bridge?

Four players form two partnerships: **North/South** vs. **East/West**. Partners sit across from each other. A standard 52-card deck is dealt out, so each player gets 13 cards. Each deal has three stages: **bidding**, **play**, and **scoring**.

- **Card ranking (high to low):** A K Q J 10 9 8 7 6 5 4 3 2
- **Suit ranking (for bidding, low to high):** Clubs < Diamonds < Hearts < Spades < No Trump

### 1. Bidding

Starting with the dealer and going clockwise, each player either **passes** or makes a **bid**: a level (1-7) and a suit or No Trump, such as "3 Hearts". A bid is a promise that your partnership will win at least **6 + level** tricks.

Each bid must beat the one before it: a higher level, or the same level with a higher-ranked suit. Bidding ends after **three passes in a row** following a bid. If all four players pass, the cards are redealt.

The last bid is the **contract**. Its suit is the **trump suit** (or there is no trump for No Trump). The **declarer** is the player on the winning side who first named that suit, and the declarer's partner is the **dummy**.

### 2. Play

1. The player to the declarer's left leads the first card.
2. The dummy's hand is then laid face-up. The declarer plays both their own hand and the dummy's.
3. Each player plays one card per trick, clockwise. You **must follow suit** if you can; if you can't, you may play any card.
4. The **highest trump** wins the trick. If no trump was played, the **highest card of the suit led** wins.
5. The winner leads the next trick. After 13 tricks, play ends.

### 3. Scoring

If the declarer's side wins at least as many tricks as the contract needs (6 + level), the contract is **made**, and they score:

| Suit | Points per trick bid (above the first 6) |
|------|------------------------------------------|
| Clubs, Diamonds | 20 |
| Hearts, Spades | 30 |
| No Trump | 40 for the first, 30 for each after |

plus points for any extra tricks, a **bonus of 300** if the contract scores 100 or more (a "game") or 50 otherwise, and bonuses for small slam (level 6) and grand slam (level 7). If the contract is **not made**, the defenders score **50 points per missing trick**.

> This project uses a simplified version of bridge: no doubling or redoubling, no vulnerability, and no rubber. Each deal is scored on its own and added to a running total.

For a full explanation of the real game, see the [ACBL guide to learning bridge](https://www.acbl.org/learn_page/how-to-play-bridge/).

---

## How the Program Works

1. The program seats you in **South** with three computer players.
2. For each deal it shuffles and deals 13 cards to each player.
3. **Auction:** starting with the dealer, each player bids or passes. You type a bid like `1H`, `3NT`, or `pass`. Illegal bids are rejected and you are asked again.
4. The program determines the contract, declarer, and dummy.
5. **Play:** after the opening lead the dummy is shown. You type the card to play, like `AS` for the Ace of Spades. If you must follow suit, other cards are rejected. If you are the declarer, you also play the dummy's cards.
6. After 13 tricks, the deal is scored and the running totals are shown.
7. You can then play another deal or quit.

**Computer players** bid from their point count (A=4, K=3, Q=2, J=1): they open with 13 or more points, support their partner with 6 or more, and otherwise pass. They play a random legal card.

---

## Class Diagram

Each class has its own header in [`include/`](include/).

```mermaid
classDiagram
    class Card {
        -Suit suit_
        -Rank rank_
        +suit() Suit
        +rank() Rank
        +highCardPoints() int
        +toString() string
    }
    class Hand {
        -vector~Card~ cards_
        +addCard(Card) void
        +removeCard(Card) void
        +hasSuit(Suit) bool
        +cardsOfSuit(Suit) vector~Card~
        +highCardPoints() int
        +size() int
        +sort() void
    }
    class Deck {
        -vector~Card~ cards_
        +shuffle() void
        +deal() array~Hand~
    }
    class Bid {
        -int level_
        -Strain strain_
        -bool pass_
        +isPass() bool
        +level() int
        +strain() Strain
        +beats(Bid) bool
        +tricksNeeded() int
        +toString() string
    }
    class Trick {
        -int leader_
        -vector~pair~ plays_
        +addCard(int, Card) void
        +isComplete() bool
        +leadSuit() optional~Suit~
        +winner(optional~Suit~) int
    }
    class Player {
        <<abstract>>
        -int seat_
        -string name_
        +seat() int
        +name() string
        +chooseBid(Hand, Bid)* Bid
        +chooseCard(Hand, Trick, optional~Suit~)* Card
        #legalCards(Hand, Trick)$ vector~Card~
    }
    class HumanPlayer {
        -parseBid(string) optional~Bid~
        -parseCard(string) optional~Card~
        +chooseBid(Hand, Bid) Bid
        +chooseCard(Hand, Trick, optional~Suit~) Card
    }
    class ComputerPlayer {
        -mt19937 rng_
        -longestSuit(Hand) Strain
        +chooseBid(Hand, Bid) Bid
        +chooseCard(Hand, Trick, optional~Suit~) Card
    }
    class Scoreboard {
        -array~int~ totals_
        -trickPoints(Bid) int
        -pointsPerTrick(Strain) int
        +recordDeal(Bid, int, int) int
        +score(int) int
    }
    class Game {
        -array~unique_ptr~ players_
        -array~Hand~ hands_
        -Deck deck_
        -Scoreboard scoreboard_
        -int dealer_
        +run() void
        -playDeal() void
        -runAuction(Bid, int) bool
        -playTricks(Bid, int) int
        -showHand(Hand) void
        -showScore() void
    }

    Deck "1" *-- "52" Card
    Hand "1" *-- "0..13" Card
    Trick "1" *-- "0..4" Card
    Game "1" *-- "4" Player
    Game "1" *-- "4" Hand
    Game "1" *-- "1" Deck
    Game "1" *-- "1" Scoreboard

    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer

    Game ..> Bid : auction produces contract
    Game ..> Trick : creates one per round
    Scoreboard ..> Bid : scores contract
    Player ..> Hand : chooses from
    Player ..> Bid : returns
    Player ..> Trick : reads
```

- `*--` is **composition** (the left class owns the right one).
- `<|--` is **inheritance**.
- `..>` is a **dependency** (uses or creates).
- `*` after a method marks it abstract (pure virtual), `$` marks it static, `#` marks it protected.
- Seats are plain integers (0 = North, 1 = East, 2 = South, 3 = West), and `Suit`, `Rank`, and `Strain` are enums.

---

## Build and Run

```bash
cmake -S . -B build
cmake --build build
./build/bridge
```

Requires a C++17 compiler and CMake 3.15+.
