#include "..\\include\\Vector2.h"

const Vector2 Vector2::UnitX(1.f, 0.f);
const Vector2 Vector2::UnitY(0.f, 1.f);
const Vector2 Vector2::Zero(0.f, 0.f);
const Vector2 Vector2::One(1.f, 1.f);

Vector2 Vector2::GetNormalize() const
{
    float squared = Squared();
    if(squared <= Math::SMALL_NUMBER)
    {
        return Vector2::Zero;
    }

    float inv = Math::InvSqrt(squared);
    return Vector2(x * inv, y * inv);
}
