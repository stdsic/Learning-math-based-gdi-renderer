#ifndef __TRANSFORM_COMPONENT_H_
#define __TRANSFORM_COMPONENT_H_

#include "Matrix3x3.h"

class TransformComponent
{
private:
	Vector2 Position = Vector2::Zero;
	Vector2 Scale = Vector2::One;
	Vector2 RightVector = Vector2::UnitX;
	Vector2 UpVector = Vector2::UnitY;

	float Rotation = 0.f;

public:
	TransformComponent()
    {

    }

public:
	void SetPosition(const Vector2& _Position) { Position = _Position; }
	void AddPosition(const Vector2& _Delta) { Position += _Delta; }
	Vector2 GetPosition() const { return Position; }

public:
	void SetRotation(float _Degree) { Rotation = _Degree; Update(); }
	void AddRotation(float _Degree) { Rotation += _Degree; Update(); }
	float GetRotation() const { return Rotation; }

public:
	void SetScale(const Vector2& _Scale) { Scale = _Scale; }
	Vector2 GetScale() const { return Scale; }

public:
	const Vector2& GetLocalX() const { return RightVector; }
	const Vector2& GetLocalY() const { return UpVector; }

public:
	Matrix3x3 GetModelingMatrix() const;

private:
	void Update();
};

inline Matrix3x3 TransformComponent::GetModelingMatrix() const
{
	return Matrix3x3(
            Vector3(Scale.x * RightVector.x, Scale.x * RightVector.y, 0.f),
            Vector3(Scale.y * UpVector.x, Scale.y * UpVector.y, 0.f),
            Vector3(Position.x, Position.y, 1.f)
            );
}

inline void TransformComponent::Update()
{
	float sin, cos;
	Math::GetSinCos(sin, cos, Rotation);

	RightVector = Vector2(cos, sin);
	UpVector = Vector2(-sin, cos);
}

#endif
