#include "Target.hpp"

#include <stdexcept>

Target::Target(Dimensions dimensions)
{
    if (dimensions_.start.x > dimensions_.end.x) { std::swap(dimensions_.end.x, dimensions_.end.x); }
    if (dimensions_.start.y > dimensions_.end.y) { std::swap(dimensions_.end.y, dimensions_.end.y); }
}

bool Target::SphereCollision(const ProjectileState& currentState, const ProjectileState& nextState)
{
    throw std::runtime_error("Not implemented");
}
