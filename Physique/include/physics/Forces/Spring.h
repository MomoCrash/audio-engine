#pragma once
#include "physics/Force.h"
#include "simulation/SceneBasics.h"
#include "simulation/SceneBasics.h"

class Spring final : public Force {
public:
    Spring(PhysicObject* base, float k) : Force() {
        m_base = base;
        m_coef = k;
    };
    ~Spring() override = default;

    PhysicObject* m_base;
    float m_coef;

    glm::vec3 GetForceApplication(PhysicObject *object) override {
        glm::vec3 basePosition  = m_base->GetPosition();
        glm::vec3 objPosition   = object->GetPosition();
        return {m_coef * (basePosition.x - objPosition.x),
            m_coef * (basePosition.y - objPosition.y),
            m_coef * (basePosition.z - objPosition.z)};
    }

};
