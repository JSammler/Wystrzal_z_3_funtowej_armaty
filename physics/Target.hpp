#pragma once


#include "ProjectileState.hpp"
#include "Vec2.hpp"

struct Dimensions
{
    Vec2 start;
    Vec2 end;
};

class Target
{
    Dimensions dimensions_;
public:
    Target(Dimensions dimensions);

    const Dimensions& dimensions() const { return dimensions_; }
    bool SphereCollision(const ProjectileState& currentState, const ProjectileState& nextState);
};