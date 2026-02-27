#ifndef __VERTEX_2D_H_
#define __VERTEX_2D_H_

#include "Vector2.h"
#include "Color.h"

class Vertex2D
{
public:
    Vertex2D()
    {

    }

    Vertex2D(const Vector2& _Position) : Position(_Position)
    {

    }

    Vertex2D(const Vector2& _Position, const Color& _Color)
        : Position(_Position), mColor(_Color)
    {
        
    }

    Vertex2D(const Vector2& _Position, const Color& _Color, const Vector2& _UV) : Position(_Position), mColor(_Color), UV(_UV)
    {

    }

public:
    Vertex2D operator *(float Scalar) const
    {
        return Vertex2D(
                Position * Scalar,
                mColor * Scalar,
                UV * Scalar
                );
    }

    Vertex2D operator +(const Vertex2D &Other) const
    {
        return Vertex2D(
                Position + Other.Position,
                mColor + Other.mColor,
                UV + Other.UV
                );
    }

    Vector2 Position;
    Color mColor;
    Vector2 UV;
};

#endif

