#pragma once
#include "Scene.h"

class SceneBasics final : public Scene {
public:
    SceneBasics();
    ~SceneBasics() override = default;

private:
    void Update() override;
    void FixedUpdate(double deltaTime) override;
    void Draw2D() override;
    void Draw3D() override;
};