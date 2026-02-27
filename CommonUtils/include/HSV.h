#ifndef __HSV_H_
#define __HSV_H_

#include "Color.h"

class HSV
{
public:
	float H;
	float S;
	float V;

public:
    HSV(float _H = 0.f, float _S = 1.f, float _V = 1.f) : H(_H), S(_S), V(_V)
    {

    }

public:
    Color ToColor() const
    {
        float R = 0.f, G = 0.f, B = 0.f;

        int i = (int)(H * 6.f);
        float f = H * 6.f - i;
        float p = V * (1.f - S);
        float q = V * (1 - f * S);
        float t = V * (1 - (1 - f) * S);

        if(i>=6){ i = 0; }
        if(i==0){ R = V, G = t, B = p; }
        if(i==1){ R = q, G = V, B = p; }
        if(i==2){ R = p, G = V, B = t; }
        if(i==3){ R = p, G = q, B = V; }
        if(i==4){ R = t, G = p, B = V; }
        if(i==5){ R = V, G = p, B = q; }

        return Color(R,G,B);
    }
};

#endif
