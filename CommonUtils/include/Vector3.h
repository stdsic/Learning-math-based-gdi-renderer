#ifndef __VECTOR3_H_
#define __VECTOR3_H_
#include "Math.h"

class Vector3
{
public:
    static const Vector3 UnitX;
    static const Vector3 UnitY;
    static const Vector3 UnitZ;
    static const Vector3 Zero;
    static const Vector3 One;

    float x,y,z;

public:
    Vector3() : x(0.f), y(0.f), z(0.f)
    {

    }

    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z)
    {

    }

    Vector3(const Vector3& Other) : x(Other.x), y(Other.y), z(Other.z)
    {
        
    }

public:
    Vector3 operator -() const;
    Vector3& operator =(const Vector3&) = default;

public:
    Vector3 operator *(float rhs) const;
    Vector3 operator /(float rhs) const;
    Vector3& operator *=(float rhs);
    Vector3& operator /=(float rhs);

public:
    Vector3 operator +(const Vector3& Other) const;
    Vector3 operator -(const Vector3& Other) const;

    // dot
    Vector3 operator *(const Vector3& Other) const;

public:
    Vector3& operator +=(const Vector3& Other);
    Vector3& operator -=(const Vector3& Other);

public:
    float Squared() const;
    float Length() const;
    float Dot(const Vector3& Other) const;
    void Normalize();
	Vector3 GetNormalize() const;

    // Vector3 Cross(const Vector3& Other) const;
};

inline Vector3 Vector3::operator -() const
{
    return Vector3(-x, -y, -z);
}

inline Vector3 Vector3::operator *(float rhs) const
{
    return Vector3(x * rhs, y * rhs, z * rhs);
}

inline Vector3 Vector3::operator /(float rhs) const
{
    return Vector3(x / rhs, y / rhs, z / rhs);
}

inline Vector3& Vector3::operator *=(float rhs)
{
    x *= rhs;
    y *= rhs;
    z *= rhs;
    return *this;
}

inline Vector3& Vector3::operator /=(float rhs)
{
    x /= rhs;
    y /= rhs;
    z /= rhs;
    return *this;
}

inline Vector3 Vector3::operator +(const Vector3& Other) const
{
    return Vector3(x + Other.x, y + Other.y, z + Other.z);
}

inline Vector3 Vector3::operator -(const Vector3& Other) const
{
    return Vector3(x - Other.x, y - Other.y, z - Other.z);
}

inline Vector3 Vector3::operator *(const Vector3& Other) const
{
    return Vector3(x * Other.x, y * Other.y, z * Other.z);
}

inline Vector3& Vector3::operator +=(const Vector3& Other)
{
    x += Other.x;
    y += Other.y;
    z += Other.z;
    return *this;
}

inline Vector3& Vector3::operator -=(const Vector3& Other)
{
    x -= Other.x;
    y -= Other.y;
    z -= Other.z;
    return *this;
}

inline float Vector3::Squared() const
{
    return x * x + y * y + z * z;
}

inline float Vector3::Length() const
{
    return sqrt(Squared());
}

inline float Vector3::Dot(const Vector3& Other) const
{
    return x * Other.x + y * Other.y + z * Other.z;
}

inline void Vector3::Normalize()
{
    *this = GetNormalize();   
}

#endif
