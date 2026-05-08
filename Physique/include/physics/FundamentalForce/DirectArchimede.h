#pragma once

#include "physics/PhysicObject.h"
#include "physics/FundamentalForce.h"
#include "physics/CoefCollision.h"

class DirectArchimedes : public FundamentalForce {

public:
    DirectArchimedes(CoefRestitution::Element element, float elementDensity) : FundamentalForce(ForceType::DIRECT), m_element(element), m_elementDensity(elementDensity) {};
    ~DirectArchimedes() override = default;

    void ApplyForce(PhysicObject* obj1, PhysicObject* obj2, CollisionPoints* pCollisionPoint = nullptr) override
    {

        PhysicObject* pFluide = nullptr;
        PhysicObject* pSolid  = nullptr;

        if (obj1->GetElement() == m_element && obj2->GetElement() != m_element)
        {
            pFluide = obj1;
            pSolid  = obj2;
        }
        else if (obj2->GetElement() == m_element && obj1->GetElement() != m_element)
        {
            pSolid = obj1;
            pFluide = obj2;
        }
        else 
            return;

        double FA = m_elementDensity * GetVolumeInFluid(pFluide, pSolid) * GRAVITY;
        
        pSolid->AddAcceleration({ 0.0f,FA,0.0f} );
    };

    float GetVolumeInFluid(PhysicObject* fluid, PhysicObject* solid)
    {
        double highestPointSolide = solid->GetPosition().y + solid->GetExtend().y;
        double highestPointFluid = fluid->GetPosition().y + fluid->GetExtend().y;

        if (highestPointSolide <= highestPointFluid) // fully immerged
        {
            switch (solid->GetShape())
            {
            case Shape::SPHERE:
                return 4.0f / 3.0f * 3.14f * glm::pow(solid->GetExtend().x * 0.01f, 3);
                break;
            case Shape::CUBE:
                return solid->GetExtend().x * solid->GetExtend().y * solid->GetExtend().z * 0.01f;
                break;
            default:
                break;
            }
        }else
        {
            float distSurfaceSolid = highestPointFluid - solid->GetPosition().y; // Solid Origin To Fluid surface
            float heightInFluid = solid->GetExtend().y + distSurfaceSolid;

            switch (solid->GetShape())
            {
            case Shape::SPHERE:
                return 3.14f/3.0f * (heightInFluid* heightInFluid) * (3*solid->GetExtend().x - heightInFluid) * 0.01f;
                break;
            case Shape::CUBE:
                return heightInFluid * solid->GetExtend().x * solid->GetExtend().z * 0.01f;
                break;
            default:
                break;
            }
        }



    }

private:
    float const GRAVITY = 9.81f;
    CoefRestitution::Element m_element;
    float m_elementDensity;
};