
#pragma once
#include "Deck.h"
#include "Hand.h"
#include <string>

enum class GameState
{
    PLAYER_TURN,
    DEALER_TURN,
    ROUND_OVER
};

class Blackjack
{
private:
    int wins = 0;
    int losses = 0;
    int draws = 0;
    Deck deck;
    Hand player;
    Hand dealer;

    GameState state;
    std::string result;

    void CheckWinner();

public:
    Blackjack();

    int GetWins() const;
    int GetLosses() const;
    int GetDraws() const;
    int GetRounds() const;
    float GetWinRate() const;

    void ResetStats();

    void StartRound();
    void Hit();
    void Stand();
    void DealerTurn();

    const Hand& GetPlayer() const;
    const Hand& GetDealer() const;

    GameState GetState() const;
    std::string GetResult() const;
};
