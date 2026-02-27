#ifndef __VECTOR2_H_
#define __VECTOR2_H_
#include "Math.h"

class Vector2
{
public:
    static const Vector2 UnitX;
    static const Vector2 UnitY;
    static const Vector2 Zero;
    static const Vector2 One;

    float x, y;

public:
    Vector2() : x(0.f), y(0.f)
    {

    }

    Vector2(float _x, float _y) : x(_x), y(_y)
    {

    }

    Vector2(const Vector2& Other) : x(Other.x), y(Other.y)
    {

    }

public:
    Vector2 operator -() const;
    Vector2& operator =(const Vector2&) = default;

public:
    Vector2 operator *(float rhs) const;
    Vector2 operator /(float rhs) const;
    Vector2& operator *=(float rhs);
    Vector2& operator /=(float rhs);

public:
    Vector2 operator +(const Vector2& Other) const;
    Vector2 operator -(const Vector2& Other) const;

    // dot
    Vector2 operator *(const Vector2& Other) const;

public:
    Vector2& operator +=(const Vector2& Other);
    Vector2& operator -=(const Vector2& Other);

public:
    float Squared() const;
    float Length() const;
    float Dot(const Vector2& Other) const;
    void Normalize();
	Vector2 GetNormalize() const;
};

inline Vector2 Vector2::operator -() const
{
    return Vector2(-x, -y);
}

inline Vector2 Vector2::operator *(float rhs) const
{
    return Vector2(x * rhs, y * rhs);
}

inline Vector2 Vector2::operator /(float rhs) const
{
    return Vector2(x / rhs, y / rhs);
}

inline Vector2& Vector2::operator *=(float rhs)
{
    x *= rhs;
    y *= rhs;
    return *this;
}

inline Vector2& Vector2::operator /=(float rhs)
{
    x /= rhs;
    y /= rhs;
    return *this;
}

inline Vector2 Vector2::operator +(const Vector2& Other) const
{
    return Vector2(x + Other.x, y + Other.y);
}

inline Vector2 Vector2::operator -(const Vector2& Other) const
{
    return Vector2(x - Other.x, y - Other.y);
}

inline Vector2 Vector2::operator *(const Vector2& Other) const
{
    return Vector2(x * Other.x, y * Other.y);
}

inline Vector2& Vector2::operator +=(const Vector2& Other)
{
    x += Other.x;
    y += Other.y;
    return *this;
}

inline Vector2& Vector2::operator -=(const Vector2& Other)
{
    x -= Other.x;
    y -= Other.y;
    return *this;
}

inline float Vector2::Squared() const
{
    return x * x + y * y;
}

inline float Vector2::Length() const
{
    return sqrt(Squared());
}

inline float Vector2::Dot(const Vector2& Other) const
{
    return x * Other.x + y * Other.y;
}

inline void Vector2::Normalize()
{
    *this = GetNormalize();   
}

#endif
