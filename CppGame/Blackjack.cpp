
#include "Blackjack.h"

Blackjack::Blackjack()
{
    StartRound();
}

void Blackjack::StartRound()
{
    deck = Deck();
    deck.Shuffle();

    player.Clear();
    dealer.Clear();

    result = "";
    state = GameState::PLAYER_TURN;

    for (int i = 0; i < 2; i++)
    {
        player.AddCard(deck.Draw());
        dealer.AddCard(deck.Draw());
    }

    // Check for natural Blackjack
    if (player.GetValue() == 21 ||
        dealer.GetValue() == 21)
    {
        CheckWinner();
    }
}

void Blackjack::Hit()
{
    if (state != GameState::PLAYER_TURN)
        return;

    player.AddCard(deck.Draw());

    if (player.GetValue() > 21)
    {
        CheckWinner();
    }
    else if (player.GetValue() == 21)
    {
        Stand();
    }
}

void Blackjack::Stand()
{
    if (state != GameState::PLAYER_TURN)
        return;

    state = GameState::DEALER_TURN;
}

void Blackjack::DealerTurn()
{
    if (state != GameState::DEALER_TURN)
        return;

    if (dealer.GetValue() < 17)
        {
            dealer.AddCard(deck.Draw());
        }
    else
        {
            CheckWinner();
        }
}

void Blackjack::CheckWinner()
{
    if (state == GameState::ROUND_OVER)
        return;

    int p = player.GetValue();
    int d = dealer.GetValue();

    if (p > 21)
    {
        result = "Player Bust! You Lose!";
        losses++;
    }
    else if (d > 21)
    {
        result = "Dealer Bust! You Win!";
        wins++;
    }
    else if (p > d)
    {
        result = "You Win!";
        wins++;
    }
    else if (p < d)
    {
        result = "You Lose!";
        losses++;
    }
    else
    {
        result = "Push! Draw!";
        draws++;
    }

    state = GameState::ROUND_OVER;
}

const Hand& Blackjack::GetPlayer() const
{
    return player;
}

const Hand& Blackjack::GetDealer() const
{
    return dealer;
}

GameState Blackjack::GetState() const
{
    return state;
}

std::string Blackjack::GetResult() const
{
    return result;
}
int Blackjack::GetWins() const
{
    return wins;
}

int Blackjack::GetLosses() const
{
    return losses;
}

int Blackjack::GetDraws() const
{
    return draws;
}

int Blackjack::GetRounds() const
{
    return wins + losses + draws;
}

float Blackjack::GetWinRate() const
{
    if (GetRounds() == 0)
        return 0.0f;

    return static_cast<float>(wins)
           / GetRounds() * 100.0f;
}

void Blackjack::ResetStats()
{
    wins = 0;
    losses = 0;
    draws = 0;
}