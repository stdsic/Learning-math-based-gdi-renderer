#ifndef __MATRIX2X2_H_
#define __MATRIX2X2_H_
#include <array>
#include "Vector2.h"

class Matrix2x2
{
	public:
		std::array<Vector2, 2> Columns;

	public:
		Matrix2x2(const Vector2& col1 = Vector2::UnitX, const Vector2& col2 = Vector2::UnitY)
			: Columns({col1, col2})
		{

		}

		const Vector2& operator [](unsigned int index) const
		{
			return Columns[index];
		}

		Vector2& operator [](unsigned int index)
		{
			return Columns[index];
		}

		Vector2 operator *(const Vector2& Other) const
		{
			Matrix2x2 tpMatrix = Transpose();
			return Vector2(
						tpMatrix[0].Dot(Other),
						tpMatrix[1].Dot(Other)
					);
		}

		Matrix2x2 operator *(float scalar) const
		{
			return Matrix2x2(
						Columns[0] * scalar,
						Columns[1] * scalar
					);
		}

		Matrix2x2 operator *(const Matrix2x2& Other) const
		{
			Matrix2x2 tpMatrix = Transpose();

			return Matrix2x2(
						Vector2(tpMatrix[0].Dot(Other[0]), tpMatrix[1].Dot(Other[0])),
						Vector2(tpMatrix[0].Dot(Other[1]), tpMatrix[1].Dot(Other[1]))
					);
		}

		Matrix2x2 Transpose() const
		{
			return Matrix2x2(
						Vector2(Columns[0].x, Columns[1].x),
						Vector2(Columns[0].y, Columns[1].y)
					);
		}
};

#endif
