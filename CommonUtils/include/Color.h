#ifndef __COLOR_H_
#define __COLOR_H_
#include "ColorRef.h"

class Color {
public:
	static const float Inv255;
    static const float ByteScale;

public:
	static const float Ratio;
	static const Color White;
	static const Color Black;
	static const Color Gray;
	static const Color WhiteGray;
	static const Color LightGray;
	static const Color Red;
	static const Color Green;
	static const Color Blue;
	static const Color Yellow;
	static const Color Cyan;
	static const Color Magenta;

public:
	float R, G, B, A;

public:
	Color()
    {

    }

	explicit Color(float _R, float _G, float _B, float _A = 1.f) : R(_R), G(_G), B(_B), A(_A)
    {

    }

	explicit Color(const ColorRef& _ColorRef)
	{
		R = float(_ColorRef.R) * Inv255;
		G = float(_ColorRef.G) * Inv255;
		B = float(_ColorRef.B) * Inv255;
		A = float(_ColorRef.A) * Inv255;
	}

	~Color()
    {

    }

public:
    Color operator +(const Color& Other) const;
    Color operator -(const Color& Other) const;
    Color operator *(const Color& Other) const;
    Color operator /(const Color& Other) const;
    Color operator +(float Value) const;
    Color operator -(float Value) const;
    Color operator *(float Value) const;
    Color operator /(float Value) const;

    bool operator ==(const Color& Other) const;
    bool operator !=(const Color& Other) const;

public:
	ColorRef ToColorRef() const;
};

inline ColorRef Color::ToColorRef() const
{
    float r = Math::CLAMP(0.f, 1.f, R);
    float g = Math::CLAMP(0.f, 1.f, G);
    float b = Math::CLAMP(0.f, 1.f, B);
    float a = Math::CLAMP(0.f, 1.f,A);

    return ColorRef(
            (int)(r * ByteScale),
            (int)(g * ByteScale),
            (int)(b * ByteScale),
            (int)(a * ByteScale)
            );
}

inline Color Color::operator +(const Color& Other) const
{
    return Color(
            R + Other.R,
            G + Other.G,
            B + Other.B
            );
}

inline Color Color::operator -(const Color& Other) const 
{
    return Color(
            R - Other.R,
            G - Other.G,
            B - Other.B
            );
}

inline Color Color::operator *(const Color& Other) const
{
    return Color(
            R * Other.R,
            G * Other.G,
            B * Other.B
            );
}

inline Color Color::operator /(const Color& Other) const
{
    return Color(
            R / Other.R,
            G / Other.G,
            B / Other.B
            );
}

inline Color Color::operator +(float Value) const
{
    return Color(
            R + Value,
            G + Value,
            B + Value
            );
}

inline Color Color::operator -(float Value) const
{
        return Color(
            R - Value,
            G - Value,
            B - Value
            );
}

inline Color Color::operator *(float Value) const
{
    return Color(
            R * Value,
            G * Value,
            B * Value
            );
}

inline Color Color::operator /(float Value) const
{
    return Color(
            R / Value,
            G / Value,
            B / Value
            );
}

inline bool Color::operator ==(const Color& Other) const
{
	return  this->R == Other.R &&
            this->G == Other.G &&
            this->B == Other.B &&
            this->A == Other.A;
}

inline bool Color::operator !=(const Color& Other) const
{
    return !(*this == Other);
}

inline Color operator +(const float& Value, const Color& C) {
    return C + Value;
}

inline Color operator -(const float& Value, const Color& C) {
    return C - Value;
}

inline Color operator *(const float& Value, const Color& C) {
    return C * Value;
}

inline Color operator /(const float& Value, const Color& C) {
    return C / Value;
}

#endif
