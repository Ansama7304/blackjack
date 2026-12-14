
#include "CardRenderer.h"
#include <algorithm>

void DrawSuit(const std::string& suit,
              float x, float y,
              float size, Color color)
{
    float r = size / 4.0f;

    if (suit == "H")
    {
        DrawCircleV({x - r, y - r}, r, color);
        DrawCircleV({x + r, y - r}, r, color);

        DrawTriangle(
            {x - 2*r, y - r},
            {x, y + 2*r},
            {x + 2*r, y - r},
            color
        );
    }
    else if (suit == "D")
    {
        DrawTriangle(
            {x, y - 2*r},
            {x - 1.5f*r, y},
            {x + 1.5f*r, y},
            color
        );

        DrawTriangle(
            {x - 1.5f*r, y},
            {x, y + 2*r},
            {x + 1.5f*r, y},
            color
        );
    }
    else if (suit == "C")
    {
        DrawCircleV({x, y - r}, r, color);
        DrawCircleV({x - r, y + r/2}, r, color);
        DrawCircleV({x + r, y + r/2}, r, color);

        DrawTriangle(
            {x, y},
            {x - r, y + 2*r},
            {x + r, y + 2*r},
            color
        );
    }
    else if (suit == "S")
    {
        DrawTriangle(
            {x, y - 2*r},
            {x - 2*r, y + r/2},
            {x + 2*r, y + r/2},
            color
        );

        DrawCircleV({x - r, y + r/2}, r, color);
        DrawCircleV({x + r, y + r/2}, r, color);

        DrawTriangle(
            {x, y},
            {x - r, y + 2*r},
            {x + r, y + 2*r},
            color
        );
    }
}

void DrawCard(const Card& card, int x, int y)
{
    Color color = (card.suit == "H" ||
                   card.suit == "D")
                   ? RED : BLACK;

    // Shadow
    DrawRectangleRounded(
        {(float)x + 4, (float)y + 4, 80, 120},
        0.12f, 8, Fade(BLACK, 0.3f)
    );

    // Card background
    DrawRectangleRounded(
        {(float)x, (float)y, 80, 120},
        0.12f, 8, RAYWHITE
    );

    // Top-left rank
    DrawText(card.rank.c_str(),
             x + 7, y + 5, 20, color);

    // Small suit
    DrawSuit(card.suit,
             x + 15, y + 35, 14, color);

    // Large center suit
    DrawSuit(card.suit,
             x + 40, y + 60, 40, color);

    // Bottom-right rank
    int width = MeasureText(card.rank.c_str(), 20);

    DrawText(card.rank.c_str(),
             x + 73 - width, y + 95, 20, color);

    // Bottom-right suit
    DrawSuit(card.suit,
             x + 65, y + 85, 14, color);
}

void DrawHiddenCard(int x, int y)
{
    DrawRectangleRounded(
        {(float)x + 4, (float)y + 4, 80, 120},
        0.12f, 8, Fade(BLACK, 0.3f)
    );

    DrawRectangleRounded(
        {(float)x, (float)y, 80, 120},
        0.12f, 8, RAYWHITE
    );

    DrawRectangle(x + 5, y + 5, 70, 110, DARKBLUE);

    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            DrawSuit(
                "D",
                x + 16 + col * 16,
                y + 15 + row * 15,
                10,
                Fade(WHITE, 0.4f)
            );
        }
    }

    DrawRectangleLines(
        x + 8, y + 8, 64, 104, GOLD
    );
}


Vector2 GetCardPosition(int count, int index, int y)
{
    int spacing = 90;

    if (count > 1)
    {
        spacing = std::min(
            90, (GetScreenWidth() - 120) / (count - 1)
        );
    }

    int totalWidth = (count - 1) * spacing + 80;
    int x = (GetScreenWidth() - totalWidth) / 2;

    return {
        (float)(x + index * spacing),
        (float)y
    };
}

void DrawHand(const Hand& hand, int y,
              bool hideCard, bool skipLast)
{
    const auto& cards = hand.GetCards();
    int count = static_cast<int>(cards.size());

    for (int i = 0; i < count; i++)
    {
        if (skipLast && i == count - 1)
            continue;

        Vector2 pos = GetCardPosition(count, i, y);

        if (hideCard && i == 1)
            DrawHiddenCard(pos.x, pos.y);
        else
            DrawCard(cards[i], pos.x, pos.y);
    }
}

