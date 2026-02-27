#ifndef __SCREEN_POINT_H_
#define __SCREEN_POINT_H_

class ScreenPoint
{
public:
	ScreenPoint()
    {

    }

	explicit ScreenPoint(int _x, int _y) : x(_x), y(_y)
    {

    }
	explicit ScreenPoint(float _x, float _y) : x((int)_x), y(_y)
    {

    }

	explicit ScreenPoint(const Vector2& _Position) : ScreenPoint(_Position.x, _Position.y)
    {

    }

public:
	ScreenPoint GetHalf() const
    {
        return ScreenPoint((int)(0.5f * x), (int)(0.5f * y));
    }

    // 종횡비
	float AspectRatio() const
    {
        return (float)x / (float)y;
    }

	static ScreenPoint ToScreenCoordinate(const ScreenPoint& _ScreenSize, const Vector2& _Position)
	{
		return ScreenPoint(_Position.x + _ScreenSize.x * 0.5f, -_Position.y + _ScreenSize.y * 0.5f);
	}

    Vector2 ToCartesianCoordinate(const ScreenPoint& _ScreenPoint)
	{
		return Vector2(x - _ScreenPoint.x * 0.5f + 0.5f, -(y + 0.5f) + _ScreenPoint.y * 0.5f);
	}

	ScreenPoint operator -(const ScreenPoint& _ScreenPoint) const;
	ScreenPoint operator +(const ScreenPoint& _ScreenPoint) const;

	int x = 0;
	int y = 0;
};

ScreenPoint ScreenPoint::operator -(const ScreenPoint& _ScreenPoint) const
{
	return ScreenPoint(x - _ScreenPoint.x, y - _ScreenPoint.y);
}

ScreenPoint ScreenPoint::operator +(const ScreenPoint& _ScreenPoint) const
{
	return ScreenPoint(x + _ScreenPoint.x, y + _ScreenPoint.y);
}

#endif
