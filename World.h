#pragma once
#include "Ball.hpp"
#include "Physics.h"
#include "Dust.h"
#include <vector>

class Painter;

class World {
public:
    World(const std::string& worldFilePath);
    void show(Painter& painter) const;
    void update(double time);

private:
    void spawnDust(const Point& position);

private:
    Point topLeft;
    Point bottomRight;
    Physics physics;
    std::vector<Ball> balls;
    std::vector<Dust> dust;
    double restTime = 0.;
};