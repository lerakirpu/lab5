#include "Dust.h"

Dust::Dust(const Point& position, const Velocity& velocity,
           const Color& color, double lifetime)
    : position_(position), velocity_(velocity),
      color_(color), timeLeft_(lifetime) {}

void Dust::update(double dt) {
    position_ = position_ + velocity_.vector() * dt;
    timeLeft_ -= dt;
}

void Dust::draw(Painter& painter) const {
    painter.draw(position_, 2.0, color_);
}

bool Dust::isAlive() const {
    return timeLeft_ > 0.0;
}