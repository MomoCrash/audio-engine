#pragma once
#include <vector>

#include "physics/Object.h"
#include "physics/Force.h"

#include "physics/CoefCollision.h"

class PhysicObject : public Object {
public:
    PhysicObject(const char* id, Shape shape, int drawLayer = 0);
    PhysicObject(Shape shape, int drawLayer = 0);

    void Update() override;

    // void ResolvePhysic(float deltaTime);
    void ComputeSelfForce();
    void ComputeCurrentSpeed(double deltaTime);
    virtual void OnCollision(PhysicObject* other, double deltaTime);
    virtual void ComputePosition(double deltaTime);

    void AddAcceleration(glm::vec<3, double> const& acceleration);
    void AddAcceleration(double x, double y, double z);
    void AddAngularVelocity(glm::vec<3, double> const&acceleration);
    void AddForce(Force* force);
    void AddForceAtPoint(glm::dvec3 const& force,
                       glm::dvec3 const& worldPoint);

    glm::mat<3, 3, double> const& GetInverseInertia() { return m_InvertInertia; };
    glm::mat<3, 3, double> const& GetInertia();

    [[nodiscard]] double const& GetMass() const { return m_mass; };
    [[nodiscard]] double const& GetVolume() const { return m_volume; }
    [[nodiscard]] double const& GetDensity() const { return m_density; }
    [[nodiscard]] double const& GetElasticity() const { return m_elasticity; }
    [[nodiscard]] glm::vec<3, double> const& GetVelocity() const { return m_velocity; };
    [[nodiscard]] glm::vec<3, double> const& GetAngularVelocity() const { return m_angularVelocity; };
    [[nodiscard]] glm::vec<3, double> const& GetAcceleration() const { return m_acceleration; };
    [[nodiscard]] glm::vec<3, double> const& GetAngularAcceleration() const { return m_angularAcceleration; };
    [[nodiscard]] CoefRestitution::Element const& GetElement() { return m_element; }

    void SetVelocity(glm::vec<3, double> const& vel) { SetVelocity(vel.x, vel.y, vel.z); };
    void SetAngularVelocity(glm::vec<3, double> const& vel) { SetAngularVelocity(vel.x, vel.y, vel.z); };
    void SetVelocity(double x, double y, double z);
    void SetAngularVelocity(double x, double y, double z);
    void SetMass(double mass) {m_mass = mass; };
    void SetVolume(double volume) {m_volume = volume; };
    void SetDensity(double density) { m_density = density; };
    void SetElasticity(double elasticity) { m_elasticity = elasticity; };
    void SetElement(CoefRestitution::Element element) { m_element = element; };
    void SetStatic() {
        m_mass = 100000000000000;
        m_isStatic = true;
    };
    void ResetForces();

    [[nodiscard]] bool const& IsDirty() const { return m_dirty; }; /* If the object has collide in this frame */
    [[nodiscard]] bool const& IsStatic() const { return m_isStatic; }; /* If the object has collide in this frame */

private:

    CoefRestitution::Element m_element = CoefRestitution::Element::Acier;
    double       m_elasticity          = { 0.90f };
    double       m_mass                = { 1.0f };
    double       m_volume              = { 1.0f };
    double       m_density             = { 1.0f };

    glm::mat<3, 3, double>  m_InvertInertia         = glm::mat3x3(1.f);
    glm::mat<3, 3, double>  m_Inertia               = glm::mat3x3(1.f);
    glm::mat<3, 3, float>   m_rotationSpeed         = glm::mat3x3(0.f);

    glm::vec<3, double>     m_torque                = glm::vec3(0.f); /* Torque = Force perpendiculaire * R in N/m */
    glm::vec<3, double>     m_angularAcceleration   = glm::vec3(0.f); /* angular acceleration = Somme des torque / Inertia *  */
    glm::vec<3, double>     m_angularVelocity       = glm::vec3(0.f); /* angular velocity */

    glm::vec<3, double>     m_velocity              = glm::vec3(0.0f);
    glm::vec<3, double>     m_acceleration          = glm::vec3(0.0f);



    bool        m_dirty     = false;
    bool        m_isStatic  = false;

    bool        m_selfForceApplied = false;

    std::vector<Force*> m_force;

};