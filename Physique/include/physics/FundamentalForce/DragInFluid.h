#pragma once
#include "physics/PhysicObject.h"
#include "physics/FundamentalForce.h"
#include "physics/CoefCollision.h"

class DragInFluid : public FundamentalForce {
public:
    DragInFluid(CoefRestitution::Element element, float density) : FundamentalForce(ForceType::DIRECT), m_element(element), m_density(density) {};
    ~DragInFluid() override = default;

    void ApplyForce(PhysicObject *obj1, PhysicObject *obj2, CollisionPoints* pCollisionPoint = nullptr) override
    {
        if (obj1->GetElement() == m_element && obj2->GetElement() != m_element)
        {
            obj2->AddAcceleration(CalculateAcceleration(obj2));
        }
        else if (obj2->GetElement() == m_element && obj1->GetElement() != m_element)
        {
            obj1->AddAcceleration(CalculateAcceleration(obj1));
        }
        else
            return;
    }

    glm::vec3 CalculateAcceleration(PhysicObject* solid)
    {
        glm::vec3 speed = solid->GetVelocity();
        float surface = 0.0f;
        float coef = 0.0f;
        glm::vec3 sqSpeed = (-speed * glm::abs(speed));
        switch (solid->GetShape()) {
        case Shape::CUBE:
            coef = 1.15f;
            surface = FrictionCube(solid) * 0.01f;
            break;
        case Shape::SPHERE:
            coef = 0.47f;
            surface = (2 * glm::pi<float>() * (solid->GetExtend().x * solid->GetExtend().x)) * 0.01f;
            break;
        default:
            break;
        }
        return (1.0f / 2.0f) * m_density * surface * coef * sqSpeed;
    }

private:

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

    CoefRestitution::Element m_element;
    float m_density;
};
