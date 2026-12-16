#include "Ball.hpp"
#include <cmath>

Ball::Ball(const Point& center, const Velocity& velocity,
           double radius, const Color& color, bool collidable)
    : center_(center), velocity_(velocity),
      radius_(radius), color_(color), collidable_(collidable) {}

void Ball::setVelocity(const Velocity& velocity) {
    velocity_ = velocity;
}

Velocity Ball::getVelocity() const {
    return velocity_;
}

void Ball::draw(Painter& painter) const {
    painter.draw(center_, radius_, color_);
}

void Ball::setCenter(const Point& center) {
    center_ = center;
}

Point Ball::getCenter() const {
    return center_;
}

double Ball::getRadius() const {
    return radius_;
}

double Ball::getMass() const {
    static const double PI = std::acos(-1.0);
    return PI * radius_ * radius_ * radius_ * 4.0 / 3.0;
}

Color Ball::getColor() const {
    return color_;
}

bool Ball::isCollidable() const {
    return collidable_;
}