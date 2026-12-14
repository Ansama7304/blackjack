
#include "Hand.h"

void Hand::AddCard(Card card)
{
    cards.push_back(card);
}

int Hand::GetValue() const
{
    int total = 0;
    int aces = 0;

    for (const Card& card : cards)
    {
        total += card.value;

        if (card.rank == "A")
        {
            aces++;
        }
    }

    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return total;
}

void Hand::Clear()
{
    cards.clear();
}

const std::vector<Card>& Hand::GetCards() const
{
    return cards;
}
