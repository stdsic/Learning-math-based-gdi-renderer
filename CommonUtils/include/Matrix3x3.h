#ifndef __MATRIX3X3_H_
#define __MATRIX3X3_H_
#include <array>
#include "Vector3.h"

class Matrix3x3
{
public:
    std::array<Vector3, 3> Columns;

public:
    Matrix3x3(
            const Vector3& col1 = Vector3::UnitX,
            const Vector3& col2 = Vector3::UnitY,
            const Vector3& col3 = Vector3::UnitZ
            )
        : Columns({col1, col2, col3})
    {

    }

    const Vector3& operator [](unsigned int index) const
    {
        return Columns[index];
    }

    Vector3& operator [](unsigned int index)
    {
        return Columns[index];
    }

	Matrix3x3 Transpose() const {
		return Matrix3x3(
			Vector3(Columns[0].x, Columns[1].x, Columns[2].x),
			Vector3(Columns[0].y, Columns[1].y, Columns[2].y),
			Vector3(Columns[0].z, Columns[1].z, Columns[2].z)
		);
	}

	Vector3 operator *(const Vector3& Other) const {
		Matrix3x3 Temp = Transpose();

		return Vector3(
			Temp[0].Dot(Other),
			Temp[1].Dot(Other),
			Temp[2].Dot(Other)
		);
	}

	Matrix3x3 operator *(const Matrix3x3& Other) const {
		Matrix3x3 Temp = Transpose();

		return Matrix3x3(
			Vector3(
				Temp[0].Dot(Other[0]),
				Temp[1].Dot(Other[0]),
				Temp[2].Dot(Other[0])
			),
			Vector3(
				Temp[0].Dot(Other[1]),
				Temp[1].Dot(Other[1]),
				Temp[2].Dot(Other[1])
			),
			Vector3(
				Temp[0].Dot(Other[2]),
				Temp[1].Dot(Other[2]),
				Temp[2].Dot(Other[2])
			)
		);
	}
};

#endif
