#pragma once
#include "physics/Force.h"
#include "physics/PhysicObject.h"
#include "simulation/SceneBasics.h"
#include "simulation/SceneBasics.h"

class Drag : public Force {

public:
    Drag(float density) : Force(), m_density(density) {};
    ~Drag() = default;

    float m_density;

    glm::vec3 GetForceApplication(PhysicObject *object) override {

        glm::vec3 speed = object->GetVelocity();
        float surface = 0.0f;
        float coef = 0.0f;
        glm::vec3 sqSpeed = (-speed * glm::abs(speed));
        switch (object->GetShape()) {
            case Shape::CUBE:
                coef = 1.15f;
                surface = FrictionCube(object);
                break;
            case Shape::SPHERE:
                coef = 0.47f;
                surface = (2 * glm::pi<float>() * (object->GetExtend().x * object->GetExtend().x));
                break;
            default:
                break;
        }

        return (1/2) * m_density * surface * coef * sqSpeed;
    };

    float FrictionCube(PhysicObject* obj) {

        std::vector<glm::vec3> normals = {
        {1, 0, 0},
        {-1, 0, 0},
        {0, 1, 0},
        {0, -1, 0},
        {0, 0, 1},
        {0, 0, -1}
        };

        glm::vec3 fwr = obj->GetForward();

        float friction = 0.f;
        for (auto& normal : normals) {
            float direction = glm::dot(fwr, normal);
            if (direction > 0)
                friction += (obj->GetExtend().x * 2.f) * (obj->GetExtend().x * 2.f) * direction;
        }
        return friction;
    }

};
