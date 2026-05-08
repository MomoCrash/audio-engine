#pragma once
#include "physics/Force.h"

class ForceNull : public Force{

public:
    ForceNull();
    ~ForceNull() override = default;

    glm::vec3 GetForceApplication(PhysicObject *object) override {
        return glm::vec3(0.0f, 0.0f, 0.0f);
    };

    static ForceNull* Instance() {
        static ForceNull zeroForce;
        return &zeroForce;
    }



};

inline ForceNull::ForceNull() : Force() {
}
