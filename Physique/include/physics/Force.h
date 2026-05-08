#pragma once

#include <functional>

#include "framework.h"

class PhysicObject;
class Force {
public:
    Force() {};
    virtual ~Force() = default;

    /* Base method to resolve force on objects */
    // Prends un Physic Object en entree et renvoie un vector3(Force en x,y et z)
    virtual glm::vec3 GetForceApplication(PhysicObject* object) = 0;

    void SetApplicationPoint(glm::vec<3, double> const& applicationPoint);
    [[nodiscard]] glm::vec<3, double> const& GetApplicationPoint() const { return m_applicationPoint; };
    [[nodiscard]] bool const& HasEnded() const { return m_hasEnded; }

protected:
    bool m_hasEnded = false;
    glm::vec<3, double> m_applicationPoint = glm::vec<3, double>(0.);
};

inline void Force::SetApplicationPoint(glm::vec<3, double> const& applicationPoint) {
    m_applicationPoint = applicationPoint;
}
