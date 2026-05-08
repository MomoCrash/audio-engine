#pragma once
#include "Scene.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Impulse.h"
#include "physics/Forces/Weight.h"

class SceneSlope final : public Scene {
public:
    SceneSlope();
    ~SceneSlope() override = default;

private:
    void Update() override;
    void FixedUpdate(double deltaTime) override;
    void Draw2D() override;
    void Draw3D() override;
    void Shoot();
    PhysicObject* ball1;

    Force* weight = new Weight();
    Force* drag = new Drag(500.293);
    Force* implse = new Impulse(DELTA_TIME, {0, 0, 0});
};
