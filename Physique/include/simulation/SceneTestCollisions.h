#pragma once
#include "Scene.h"

class SceneTestCollisions final : public Scene {
public:
    SceneTestCollisions();
    ~SceneTestCollisions() override = default;

private:
    void Update() override;
    void FixedUpdate(double deltaTime) override;
    void Draw2D() override;
    void Draw3D() override;
};
