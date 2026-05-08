#pragma once
#include "physics/TimerForce.h"
#include "simulation/SceneBasics.h"
#include "simulation/SceneBasics.h"

class Impulse final : public TimerForce {

public:
    Impulse(float delay, glm::vec3 force) : TimerForce(delay), m_force(force) {};
    ~Impulse() override = default;

    glm::vec3 m_force;

    glm::vec3 GetForceApplication(PhysicObject* object) override {
        TimerForce::Update();
        return m_force;
    }

    void SetForce(glm::vec3 forceDir) { m_force = forceDir; }
};
