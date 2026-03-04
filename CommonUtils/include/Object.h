#ifndef __OBJECT_H_
#define __OBJECT_H_
#include "InputManager.h"
#include "Vector2.h"
#include "TransformComponent.h"

class Object {
public:
    enum ShapeType { None, Ellipse, Rectangle };

private:
    ShapeType Shape;
    Vector2 Position;
    Object *Target;

    TransformComponent Transform;

    union {
        struct {
            float width;
            float height;
        } rect;

        struct {
            float radiusX;
            float radiusY;
        } ellipse;
    };

public :
    Object() : Shape(None), Position(), Target(NULL) { }
    Object(ShapeType _Shape) : Shape(_Shape), Position(), Target(NULL) { }
    Object(float x, float y, ShapeType _Shape) : Shape(_Shape), Position(x,y), Target(NULL) { }
    Object(Vector2 _Position, ShapeType _Shape) : Shape(_Shape), Position(_Position), Target(NULL) { }
    virtual ~Object() { }

public:
    virtual void Update()
    {

    }
    virtual void Render(HWND hWnd, HDC hdc)
    {
        (void)hWnd;
        (void)hdc;

    }
    void SetTarget(Object *_Target)
    {
        Target = _Target;   
    }

    Object* GetTarget() const
    {
        return Target;
    }

public:
    void SetShapeType(ShapeType NewType) { Shape = NewType; }
    ShapeType GetShapeType() const { return Shape; }

public:
    void SetRect(float w, float h)
    {
        rect.width = w;
        rect.height = h;
    }

    void GetRect(float *w, float *h)
    {
        *w = rect.width;
        *h = rect.height;
    }

    void SetRadius(float rx, float ry)
    {
        ellipse.radiusX = rx;
        ellipse.radiusY = ry;
    }

    void GetRadius(float *rx, float *ry)
    {
        *rx = ellipse.radiusX;
        *ry = ellipse.radiusY;
    }

public:
    void SetPosition(Vector2 NewPosition)
    {
        Position = NewPosition;
    }

    void SetPosition(float x, float y)
    {
        Position.x = x;
        Position.y = y;
    }

    Vector2 GetPosition()
    {
        return Position;
    }

    void GetPosition(float *x, float *y)
    {
        *x = Position.x;
        *y = Position.y;
    }

public:
	TransformComponent& GetTransform() { return Transform; }
	const TransformComponent& GetTransform() const { return Transform; }

};

#endif
