#pragma once

#include "physics/Force.h"
#include "physics/PhysicObject.h"

class Archimedes : public Force {

public:
    Archimedes(float density) : m_density(density) {};
    ~Archimedes() override = default;

    glm::vec3 GetForceApplication(PhysicObject* object) override
    {
        return { 0.0f, m_density * object->GetVolume() * GRAVITY,0.0f };
    };

private:
    float const GRAVITY = 9.81f;
    float m_density;
};