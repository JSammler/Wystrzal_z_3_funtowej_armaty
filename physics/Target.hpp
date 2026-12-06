#pragma once
#include <stdexcept>

#include "ProjectileState.hpp"
#include "Vec2.hpp"

struct Dimensions
{
    Vec2 start = {2.0, 0.0};
    Vec2 end = {3.0, 1.0};
};

struct CollisionResult
{
    bool collided = false;
    double f = 0.0;

    explicit operator bool() const { return collided; }
};

class Target
{
    Dimensions _dimensions;
public:
    bool active = true;

    Target(const Dimensions& dimensions = {});

    void setStartX(double x) { _dimensions.start.x = x >= 0 ? x : throw std::runtime_error("Target must be no the graph"); }
    void setStartY(double y) { _dimensions.start.y = y >= 0 ? y : throw std::runtime_error("Target must above the ground"); }
    void setEndX(double x) { _dimensions.end.x = x > 0 ? x : throw std::runtime_error("Target must be no the graph"); }
    void setEndY(double y) { _dimensions.end.y = y > 0 ? y : throw std::runtime_error("Target must above the ground"); }

    double getStartX() const { return _dimensions.start.x; };
    double getStartY() const { return _dimensions.start.y; };
    double getEndX() const { return _dimensions.end.x; };
    double getEndY() const { return _dimensions.end.y; };

    CollisionResult SphereCollision(const ProjectileState& currentState, const ProjectileState& nextState);
};