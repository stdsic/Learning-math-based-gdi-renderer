#ifndef __COLOR_REF_H_
#define __COLOR_REF_H_

#include <windows.h>
#include "Math.h"

class ColorRef
{
public:
    union 
    { 
        struct 
        { 
            BYTE B, G, R, A; 
        };

        UINT32 ColorValue;
    };

public:
    ColorRef() : B(0), G(0), R(0), A(0) 
    {

    }

    explicit ColorRef(BYTE _R, BYTE _G, BYTE _B, BYTE _A = 255) : B(_B), G(_G), R(_R), A(_A)
    {

    }

    explicit ColorRef(UINT32 _ColorValue) : ColorValue(_ColorValue)
    {

    }

public:
    UINT32& GetColorRef() { return ColorValue; }
    const UINT32& GetColorRef() const { return ColorValue; }

public:
	COLORREF ToWndColorRef() const;
	operator int() { return (int)ToWndColorRef(); }

public:
    bool operator ==(const ColorRef& Other) const;
    bool operator !=(const ColorRef& Other) const;
    void operator +=(const ColorRef& Other);
};

inline COLORREF ColorRef::ToWndColorRef() const
{
    COLORREF ret = RGB(R, G, B);
    return ret;
}

inline bool ColorRef::operator ==(const ColorRef& Other) const
{
    return GetColorRef() == Other.GetColorRef();
}

inline bool ColorRef::operator !=(const ColorRef& Other) const
{
    return GetColorRef() != Other.GetColorRef();
}

inline void ColorRef::operator +=(const ColorRef& Other)
{
    R = (BYTE)Math::CLAMP((BYTE)R + (BYTE)Other.R, 0, 255);
    G = (BYTE)Math::CLAMP((BYTE)G + (BYTE)Other.G, 0, 255);
    B = (BYTE)Math::CLAMP((BYTE)B + (BYTE)Other.B, 0, 255);
    A = (BYTE)Math::CLAMP((BYTE)A + (BYTE)Other.A, 0, 255);
}

#endif
