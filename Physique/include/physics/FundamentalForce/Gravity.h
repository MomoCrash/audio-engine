#pragma once

#include "physics/PhysicObject.h"
#include "physics/FundamentalForce.h"

class Gravity : public FundamentalForce {
public:
    const double G  = 6.67300E-11;

    Gravity() : FundamentalForce(ForceType::INDIRECT) {};
    ~Gravity() override = default;

    void ApplyForce(PhysicObject *obj1, PhysicObject *obj2, CollisionPoints* pCollisionPoint = nullptr) override {

        PROFILER_START("GRAVITY", "GRAVITY");
        glm::vec<3, double> AToBDist = obj1->GetPosition() - obj2->GetPosition();
        glm::vec<3, double> BToADist = obj2->GetPosition() - obj1->GetPosition();
        double distance = glm::length(AToBDist);

        glm::vec<3, double> AToBU = glm::normalize(AToBDist);
        glm::vec<3, double> BToAU = glm::normalize(BToADist);

        glm::vec<3, double> AToBF = -G * ( obj1->GetMass() * obj2->GetMass() / distance ) * AToBU;
        glm::vec<3, double> BToAF = -G * ( obj1->GetMass() * obj2->GetMass() / distance ) * BToAU;

        obj1->AddAcceleration(AToBF);
        obj2->AddAcceleration(BToAF);
        PROFILER_END("GRAVITY");

    }

};