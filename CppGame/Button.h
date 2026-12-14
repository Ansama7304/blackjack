
#pragma once
#include "raylib.h"
#include <string>

class Button
{
private:
    Rectangle bounds;
    std::string text;

public:
    Button(float x, float y,
           float width, float height,
           std::string label);

    bool IsHovered() const;
    bool IsClicked() const;
    void Draw(bool enabled = true) const;
};
