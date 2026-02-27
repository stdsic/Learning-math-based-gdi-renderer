#ifndef __CAMERA_OBJECT_H_
#define __CAMERA_OBJECT_H_

#include "Vector2.h"
#include "TransformComponent.h"
#include "Matrix3x3.h"

class CameraObject
{
private:		
    Vector2 ViewportSize;		
    TransformComponent Transform;

public:
    CameraObject()
    {

    }
    
public:
    TransformComponent& GetTransform()
    {
        return Transform;
    }

    const TransformComponent& GetTransform() const 
    {
        return Transform;
    }

public:
    void SetViewportSize(const Vector2 _ViewportSize) 
    {
        ViewportSize = _ViewportSize;
    }

    const Vector2& GetViewportSize() const 
    {
        return ViewportSize;
    }

public:
    Matrix3x3 GetViewMatrix() const;
};

inline Matrix3x3 CameraObject::GetViewMatrix() const
{
    Vector2 temp = Transform.GetPosition();
    Vector3 z = Vector3(-temp.x, -temp.y, 1.f);

	return Matrix3x3(Vector3::UnitX, Vector3::UnitY, z); 
}

#endif
