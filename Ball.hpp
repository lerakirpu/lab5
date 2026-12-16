#pragma once
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"
#include "Color.h"

class Ball {
public:
    Ball() = default;
    Ball(const Point& center, const Velocity& velocity,
         double radius, const Color& color, bool collidable = true);

    void setVelocity(const Velocity& velocity);
    Velocity getVelocity() const;
    void draw(Painter& painter) const;
    void setCenter(const Point& center);
    Point getCenter() const;
    double getRadius() const;
    double getMass() const;

    Color getColor() const;
    bool isCollidable() const;

private:
    Point center_{};
    Velocity velocity_{};
    double radius_{1.0};
    Color color_{};
    bool collidable_{true};
};