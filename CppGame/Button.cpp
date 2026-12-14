
#include "Button.h"

Button::Button(float x, float y,
               float width, float height,
               std::string label)
{
    bounds = {x, y, width, height};
    text = label;
}

bool Button::IsHovered() const
{
    return CheckCollisionPointRec(
        GetMousePosition(), bounds
    );
}

bool Button::IsClicked() const
{
    return IsHovered() &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Button::Draw(bool enabled) const
{
    Color color = GOLD;
    Color textColor = BLACK;

    if (!enabled)
    {
        color = DARKGRAY;
        textColor = GRAY;
    }
    else if (IsHovered())
    {
        color = YELLOW;
    }

    DrawRectangleRec(bounds, color);
    DrawRectangleLinesEx(bounds, 2, BLACK);

    int fontSize = 20;

    int textWidth = MeasureText(
        text.c_str(), fontSize
    );

    DrawText(
        text.c_str(),
        bounds.x + (bounds.width - textWidth) / 2,
        bounds.y + (bounds.height - fontSize) / 2,
        fontSize,
        textColor
    );
}
