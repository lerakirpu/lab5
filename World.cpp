#include "World.h"
#include "Painter.h"
#include <fstream>
#include <cmath>
#include <algorithm>

static constexpr double timePerTick = 0.001;

World::World(const std::string& worldFilePath) {
    std::ifstream stream(worldFilePath);

    stream >> topLeft >> bottomRight;
    physics.setWorldBox(topLeft, bottomRight);

    double radius;
    bool isCollidable;

    while (stream.peek(), stream.good()) {
        Point center;
        Velocity velocity;
        Color color;

        stream >> center >> velocity >> color >> radius
               >> std::boolalpha >> isCollidable;
        balls.emplace_back(center, velocity, radius, color, isCollidable);
    }
}

void World::show(Painter& painter) const {
    painter.draw(topLeft, bottomRight, Color(1, 1, 1));

    for (const Ball& ball : balls) {
        ball.draw(painter);
    }

    for (const Dust& d : dust) {
        d.draw(painter);
    }
}

void World::update(double time) {
    time += restTime;
    const auto ticks = static_cast<size_t>(std::floor(time / timePerTick));
    restTime = time - double(ticks) * timePerTick;

    std::vector<Point> collisions;
    physics.update(balls, ticks, &collisions);

    for (const Point& p : collisions) {
        spawnDust(p);
    }

    for (Dust& d : dust) {
        d.update(time);
    }
    dust.erase(
        std::remove_if(dust.begin(), dust.end(),
                       [](const Dust& d) { return !d.isAlive(); }),
        dust.end());
}

void World::spawnDust(const Point& position) {
    static constexpr int kCount = 8;
    static constexpr double kSpeed = 60.0;
    static constexpr double kLifetime = 0.4;
    static const double PI = std::acos(-1.0);

    for (int i = 0; i < kCount; ++i) {
        double angle = 2.0 * PI * i / kCount;
        Velocity v(kSpeed, angle);
        dust.emplace_back(position, v, Color(1, 0.9, 0.6), kLifetime);
    }
}
