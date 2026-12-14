
#include "CardAnimation.h"
#include "raymath.h"
#include <algorithm>

void CardAnimation::Play(Vector2 from, Vector2 to)
{
    start = from;
    target = to;

    elapsed = 0.0f;
    active = true;
}

void CardAnimation::Update(float dt)
{
    if (!active)
        return;

    elapsed += dt;

    if (elapsed >= duration)
    {
        elapsed = duration;
        active = false;
    }
}

Vector2 CardAnimation::GetPosition() const
{
    float t = Clamp(elapsed / duration, 0.0f, 1.0f);

    // Ease-out animation
    t = 1.0f - (1.0f-t)*(1.0f-t)*(1.0f-t);

    return Vector2Lerp(start, target, t);
}

bool CardAnimation::IsPlaying() const
{
    return active;
}
