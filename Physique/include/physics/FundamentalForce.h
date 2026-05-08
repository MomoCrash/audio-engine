#pragma once

#include "framework.h"
#include "Profiler.h"

struct CollisionPoints;
class PhysicObject;

enum ForceType {
    DIRECT,
    INDIRECT
};

class FundamentalForce {
public:
    FundamentalForce(ForceType type) : m_forceType(type) {};
    virtual ~FundamentalForce() = default;

    virtual void ApplyForce(PhysicObject* obj1, PhysicObject* obj2, CollisionPoints* pCollisionPoint = nullptr) = 0;

    ForceType GetForceType() const { return m_forceType ;}
private:
    ForceType m_forceType;
};
