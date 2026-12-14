
#pragma once
#include "raylib.h"

class CardAnimation
{
private:
    Vector2 start;
    Vector2 target;

    float elapsed = 0.0f;
    float duration = 0.35f;

    bool active = false;

public:
    void Play(Vector2 from, Vector2 to);
    void Update(float dt);

    Vector2 GetPosition() const;
    bool IsPlaying() const;
};
