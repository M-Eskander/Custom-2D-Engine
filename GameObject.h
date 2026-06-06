#pragma once
#include "GameEngine.h"

class GameObject
{
public: 
    Vector2f Position = Vector2f(0.0f, 0.0f);
    Vector2f Scale = Vector2f(1.0f, 1.0f);
    Angle Rotation = radians(0);
    bool hasCollision = false;
    bool physicsApplied = false;
    
    void PSR(Sprite &s)
    {
            Position = s.getPosition();
            Scale = s.getScale();
            Rotation = s.getRotation();
    }
};
