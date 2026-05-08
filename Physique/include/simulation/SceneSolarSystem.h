#pragma once
#include "Scene.h"

class SceneSolarSystem final : public Scene {
public:
    SceneSolarSystem();
    ~SceneSolarSystem() override = default;

private:
    void Update() override;
    void FixedUpdate(double deltaTime) override;
    void Draw2D() override;
    void Draw3D() override;

    PhysicObject* sun;

};