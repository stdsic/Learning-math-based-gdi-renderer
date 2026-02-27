#include "..\\include\\Vector3.h"
const Vector3 Vector3::UnitX(1.f, 0.f, 0.f);
const Vector3 Vector3::UnitY(0.f, 1.f, 0.f);
const Vector3 Vector3::UnitZ(0.f, 0.f, 1.f);
const Vector3 Vector3::Zero(0.f, 0.f, 0.f);
const Vector3 Vector3::One(1.f, 1.f, 1.f);

Vector3 Vector3::GetNormalize() const
{
    float squared = Squared();
    if(squared <= Math::SMALL_NUMBER)
    {
        return Vector3::Zero;
    }

    float inv = Math::InvSqrt(squared);
    return Vector3(x * inv, y * inv, z * inv);
}
