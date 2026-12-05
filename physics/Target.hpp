#pragma once


#include "ProjectileState.hpp"
#include "Vec2.hpp"

struct Dimensions
{
    Vec2 start;
    Vec2 end;
};

struct CollisionResult
{
    bool collided = false;
    double f = 0.0;
};

class Target
{
    Dimensions _dimensions;
public:
    Target(Dimensions dimensions);

    const Dimensions& dimensions() const { return _dimensions; }
    CollisionResult SphereCollision(const ProjectileState& currentState, const ProjectileState& nextState);
};