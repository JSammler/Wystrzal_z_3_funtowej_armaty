#include "Target.hpp"
#include <algorithm>
#include <stdexcept>

Target::Target(const Dimensions& dimensions)
{
    _dimensions = dimensions;

    if (_dimensions.start.x > _dimensions.end.x) { std::swap(_dimensions.end.x, _dimensions.start.x); }
    if (_dimensions.start.y > _dimensions.end.y) { std::swap(_dimensions.end.y, _dimensions.start.y); }
}

CollisionResult Target::SphereCollision(const ProjectileState& currentState, const ProjectileState& nextState)
{
    if (!active) return {};

    const double minX = _dimensions.start.x;
    const double maxX = _dimensions.end.x;
    const double minY = _dimensions.start.y;
    const double maxY = _dimensions.end.y;

    const double ax = currentState.position.x;
    const double ay = currentState.position.y;
    const double dx = nextState.position.x - ax;
    const double dy = nextState.position.y - ay;

    double tEnter = 0.0;
    double tExit  = 1.0;

    // W systemie dwójkowym operacje na liczbach zmiennoprzecinkowych powodują niedokładnosć przez co porównywanie do 0
    // liczb zmiennoprzecinkowych na których wykonano wcześniej operacje arytmetyczne może zwrócić niepoprawną wartość
    // Porównujemy do liczby na tyle małej, że niedokładność nie zostanie przeoczona
    const double EPS = 1e-12;

    if (std::abs(dx) < EPS) // |dx| == 0
    {
        if (ax < minX || ax > maxX) return {};
    }
    else
    {
        double t1 = (minX - ax) / dx;
        double t2 = (maxX - ax) / dx;
        if (t1 > t2) std::swap(t1, t2);
        tEnter = std::max(tEnter, t1);
        tExit  = std::min(tExit,  t2);
        if (tEnter > tExit) return {};
    }

    if (std::abs(dy) < EPS) // |dy| == 0
    {
        if (ay < minY || ay > maxY) return {};
    }
    else
    {
        double t1 = (minY - ay) / dy;
        double t2 = (maxY - ay) / dy;
        if (t1 > t2) std::swap(t1, t2);
        tEnter = std::max(tEnter, t1);
        tExit  = std::min(tExit,  t2);
        if (tEnter > tExit) return {};
    }

    return {true, tEnter};
}