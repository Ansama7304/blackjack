
#pragma once
#include "Card.h"
#include <vector>

class Hand
{
private:
    std::vector<Card> cards;

public:
    void AddCard(Card card);
    int GetValue() const;
    void Clear();
    const std::vector<Card>& GetCards() const;
};
