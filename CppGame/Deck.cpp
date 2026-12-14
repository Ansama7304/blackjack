
#include "Deck.h"
#include <algorithm>
#include <random>
#include <stdexcept>

Deck::Deck()
{
    std::string suits[] = {"H", "D", "C", "S"};

    std::string ranks[] = {
        "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };

    for (int s = 0; s < 4; s++)
    {
        for (int r = 0; r < 13; r++)
        {
            int value;

            if (r == 0)
                value = 11;
            else if (r >= 10)
                value = 10;
            else
                value = r + 1;

            cards.push_back({
                ranks[r], suits[s], value
            });
        }
    }
}

void Deck::Shuffle()
{
    std::random_device rd;
    std::mt19937 rng(rd());

    std::shuffle(cards.begin(), cards.end(), rng);
}

Card Deck::Draw()
{
    if (cards.empty())
        throw std::runtime_error("Deck is empty");

    Card card = cards.back();
    cards.pop_back();

    return card;
}

int Deck::Remaining() const
{
    return static_cast<int>(cards.size());
}
