#ifndef __MATH_H_
#define __MATH_H_
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

#include <cmath>

class Math
{
    public:
	static const float PI;
	static const float TAU;
	static const float RightAngle;
	static const float InvPI;
	static const float StraightAngle;
	static const float FullAngle;
	static const double SMALL_NUMBER;

	public:
	template<typename T>
	static T ABS(const T num1)
	{
		return (((num1) < (T)0) ? -(num1) : (num1));
	}

	template<typename T>
	static T MIN(const T num1, const T num2)
	{
		return (((num1) < (num2)) ? (num1) : (num2));
	}

	template<typename T>
	static T MAX(const T num1, const T num2)
	{
		return (((num1) < (num2)) ? (num2) : (num1));
	}

	template<typename T>
	static T CLAMP(const T Min, const T Max, const T num1)
	{
		return (((num1) < (Min)) ? (Min) : ((num1) < (Max)) ? (num1) : (Max));
	}

	template<typename T>
	static int TruncateToInt(T num1)
	{
		return static_cast<int>(num1);
	}

	template<typename T>
	static int RoundToInt(T num1)
	{
		return (((num1) < (T)0) ? TruncateToInt((num1) - 0.5f) : TruncateToInt((num1) + 0.5f));
	}

	template<typename T>
	static int FloorToInt(T num1)
	{
		return (((num1) < (T)0) ? (TruncateToInt(num1) - 1.f) : TruncateToInt(num1));
	}

	template<typename T>
	static int CeilToInt(T num1)
	{
		return (((num1) < (T)0) ? TruncateToInt(num1) : TruncateToInt(num1 + 1.f));
	}

	template<typename T>
	static T Lerp(T num1, T num2, float num3)
	{
        // a(1-t) + bt
		return (T)(num1 + num3 * (num2 - num1));
	}

	template<typename T>
	static T Square(T InNum)
	{
		return InNum * InNum;
	}

	static float FMOD(float num1, float oper)
	{
		if(Math::ABS(num1) <= SMALL_NUMBER)
		{
			return 0.f;
		}

		const float val = static_cast<float>(TruncateToInt(num1 / oper));
		float portion = oper * val;
		if(Math::ABS(portion) > Math::ABS(num1))
		{
			portion = num1;
		}

		return num1 - portion;
	}

	static long long int FACTORIAL(int s, int e)
	{
		if(s == e){return s;}
		if(s > e){return 1;}

		return FACTORIAL(s, (s+e) / 2) * FACTORIAL((s+e) / 2 + 1, e);
	}

	static long long int POWER(int base, int exponent)
	{
		if(exponent == 0)
		{
			return 1;
		}

		if(exponent % 2 == 0)
		{
			return POWER(base * base, exponent / 2);
		}

		return POWER(base * base, (exponent - 1) / 2) * base;
	}

	static float Deg2Rad(const float degree)
	{
		return degree * PI / StraightAngle;
	}

	static float Rad2Deg(const float radian)
	{
		return radian * StraightAngle / PI;
	}

	static float approximateSqrt(float num1)
	{
		float x = 1.f;
		int i = ((*(int*)&num1)>>1) + ((*(int*)&x)>>1);
		return *(float*)&i;
	}

	static float Sqrt(float num1)
	{
		float s = 0, e = 0;
		
		for(s = num1 * 0.5f; s != e;)
		{
			e = s;
			s = ((num1 / e) + e) * 0.5f;
		}
		
		return s;
	}

	// 바빌론
	static float Sqrt_b(float num1)
	{
		float x = 2.f;
		for(int i=0; i<10; i++)
		{
			x = (x + (num1 / x)) / 2.f;
		}
		return x;
	}

	static float InvSqrt(float num1)
	{
		float x = 1.f;
		int one = *(int*)&x;
		int magic = one + (one>>1);		// 0x5F400000
		int i = magic - ((*(int*)&num1) >> 1);
		float val = *(float*)&i;
		return val * (1.5f - 0.5f * num1 * val * val);
	}

    /*
    static float sin(float x)
    {
        x = fmod(x, Math::TAU);

        float xx = x * x;
        return x - (x * xx) / 6.0f + (x * xx * xx) / 120.0f - (x * xx * xx * xx) / 5040.0f;
    }

    static float cos(float x)
    {
        x = fmod(x, Math::TAU);

        float xx = x * x;
        return 1.0f - xx / 2.0f + (xx * xx) / 24.0f - (xx * xx * xx) / 720.0f;
    }

	static float sin(float x, int n = 15, float r = 1)
	{
		if(n > 1)
		{
			float inter = 1 - ((x * x * r) / (n * (n - 1)));
			return sin(x, n - 2, inter);
		}
		
		return x * r;
	}

	static float cos(float x, int n = 15, int deno = 2)
	{
		float inter = (x * x) / (deno * (deno - 1));

		if(n > 1)
		{
			return 1 - inter * cos(x, n - 2, deno * 2);
		}

		return inter;
	}
    */

	static void GetSinCos(float& sinf, float& cosf, float degree)
	{
		if(degree == 0.f)
		{
			sinf = 0.f;
			cosf = 1.f;
		}else if(degree == 90.f)
		{
			sinf = 1.f;
			cosf = 0.f;
		}else if(degree == 180.f)
		{
			sinf = 0.f;
			cosf = -1.f;
		}else if(degree == 270.f)
		{
			sinf = -1.f;
			cosf = 0.f;
		}else
		{
			GetSinCosRad(sinf, cosf, degree * PI / StraightAngle);
		}
	}

	static void GetSinCosRad(float& sinf, float& cosf, float radian)
	{
		sinf = sin(radian);
		cosf = cos(radian);
	}
};

#endif
