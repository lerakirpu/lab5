#pragma once
#include "Point.h"
#include "Velocity.h"
#include "Color.h"
#include "Painter.h"

class Dust {
public:
    Dust() = default;
    Dust(const Point& position, const Velocity& velocity,
         const Color& color, double lifetime);

    void update(double dt);
    void draw(Painter& painter) const;
    bool isAlive() const;

private:
    Point position_{};
    Velocity velocity_{};
    Color color_{};
    double timeLeft_{0.0};
};