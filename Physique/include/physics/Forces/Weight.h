#pragma once
#include "physics/Force.h"
#include "physics/PhysicObject.h"
#include "simulation/SceneBasics.h"
#include "simulation/SceneBasics.h"

class Weight final : public Force {
public:
    Weight();
    static constexpr float GRAVITY = 9.81f;

    glm::vec3 GetForceApplication(PhysicObject *object) override {
        return {0.f, -GRAVITY * object->GetMass(), 0.f};
    };
};

inline Weight::Weight() : Force() {}
