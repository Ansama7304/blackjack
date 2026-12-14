
#pragma once
#include "raylib.h"
#include "Card.h"
#include "Hand.h"

void DrawSuit(const std::string& suit,
              float x, float y,
              float size, Color color);

void DrawCard(const Card& card, int x, int y);

void DrawHiddenCard(int x, int y);

Vector2 GetCardPosition(int count, int index, int y);

void DrawHand(const Hand& hand, int y,
              bool hideCard = false,
              bool skipLast = false);