#include "physics/PhysicObject.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/quaternion.hpp"


PhysicObject::PhysicObject(const char* id, Shape shape, int drawLayer) : Object(id, shape, drawLayer) {
}

PhysicObject::PhysicObject(Shape shape, int drawLayer) : Object(shape, drawLayer) {
}

void PhysicObject::Update() {
    Object::Update();

    switch (GetShape()) {
        case SPHERE: {
            double inert = 2.f/5.f * GetMass() * (GetExtend().x * GetExtend().x);
            m_InvertInertia = {
                1.f / inert, 0.f, 0.f,
                0.f, 1.f / inert, 0.f,
                0.f, 0.f, 1.f / inert,
            };
            m_Inertia = {
                inert, 0.f, 0.f,
                0.f, inert, 0.f,
                0.f, 0.f, inert,
            };
            break;
        }
        case CUBE: {

            float wSq = GetExtend().x * GetExtend().x;
            float hSq = GetExtend().y * GetExtend().y;
            float dSq = GetExtend().z * GetExtend().z;
            double m = GetMass();

            m_InvertInertia = {
                1.f / (1.f/12.f*m*(hSq+dSq)), 0.f, 0.f,
                0.f, 1.f / (1.f/12.f*m*(wSq+dSq)), 0.f,
                0.f, 0.f, 1.f / (1.f/12.f*m*(wSq+hSq)),
            };

            m_Inertia = {
                (1.f/12.f*m*(hSq+dSq)), 0.f, 0.f,
                0.f, (1.f/12.f*m*(hSq+dSq)), 0.f,
                0.f, 0.f, (1.f/12.f*m*(hSq+dSq)),
            };
            break;
        }
        default: break;
    };
}

void PhysicObject::ComputeSelfForce() {
    if (m_selfForceApplied) return;
    for ( int i = 0; i < m_force.size(); i++)
    {
        Force* force = m_force[i];
        glm::vec<3, double> forceAcceleration = force->GetForceApplication(this);

        // Movement
        m_acceleration += forceAcceleration;

        if (glm::length(forceAcceleration) > 0) {
            // Angular rotation
            glm::vec<3, double> forward = GetForward();
            double angle = glm::acos(glm::dot(forceAcceleration, forward) / (glm::length(forward) * glm::length(forceAcceleration)));

            m_torque += forceAcceleration * sin(angle) * force->GetApplicationPoint();
        }
        if (force->HasEnded())
            m_force.erase(m_force.begin() + i--);
    }

    m_selfForceApplied = true;
}

void PhysicObject::ComputeCurrentSpeed(double deltaTime) {

    if (m_isStatic) {
        m_torque = glm::vec3(0.0f);
        m_acceleration = glm::vec3(0.0f);
        m_angularVelocity = glm::vec3(0.0f);
        m_angularAcceleration = glm::vec3(0.0f);
        m_velocity = glm::vec3(0.0f);
    }

    // Computation of linear velocity
    m_velocity += (m_acceleration / m_mass) * deltaTime;

    // Computation of angular velocity
    // The base of logic come from https://www.youtube.com/watch?v=4r_EvmPKOvY
    glm::mat3 R = m_rotationMatrix;
    glm::mat3 InvInertia = m_InvertInertia;

    // Convert angular velocity to world space for rotation update
    glm::vec3 wWorld = R * InvInertia * glm::transpose(R) * m_angularVelocity;

    // Build cross matrix from angular velocity
    glm::mat3 W(
        0.f,       -wWorld.z,  wWorld.y,
        wWorld.z,   0.f,      -wWorld.x,
       -wWorld.y,   wWorld.x,  0.f
    );

    // Rotation derivative
    glm::dmat3 dR = W * R;

    // Integrate rotation
    R += dR * deltaTime;

    // Should re orthonormalize the matrix
    // https://www.codefull.net/2017/07/orthonormalize-a-rotation-matrix/
    m_rotationMatrix = glm::toMat3(glm::normalize(glm::toQuat(R)));

    m_torque = glm::vec3(0.0f);
    m_acceleration = glm::vec3(0.0f);

    m_dirty = true;

}

void PhysicObject::OnCollision(PhysicObject *other, double deltaTime) {
}

void PhysicObject::ComputePosition(double deltaTime) {

    m_selfForceApplied = false;

    if (m_isStatic)
        return;

    float dt = static_cast<float>(deltaTime);

    SetPosition(m_position + glm::vec3(m_velocity.x, m_velocity.y, m_velocity.z) * dt);
    // SetRotation(m_rotation + glm::vec3(m_rotationSpeed.x, m_rotationSpeed.x, m_rotationSpeed.x) * dt);
}

void PhysicObject::AddAcceleration(glm::vec<3, double> const&acceleration) {
    m_acceleration += acceleration;
}

void PhysicObject::AddAcceleration(double x, double y, double z) {
    m_acceleration.x = x;
    m_acceleration.y = y;
    m_acceleration.z = z;
}

void PhysicObject::AddAngularVelocity(glm::vec<3, double> const&acceleration) {
    m_angularVelocity += acceleration;
}

void PhysicObject::AddForce(Force* force) {
    m_force.push_back(force);
}

void PhysicObject::AddForceAtPoint(glm::dvec3 const &force, glm::dvec3 const &worldPoint) {
    m_acceleration += force;

    glm::dvec3 r = worldPoint - glm::dvec3(GetPosition());
    m_torque += glm::cross(r, force);
}

glm::mat<3, 3, double> const & PhysicObject::GetInertia() {
    return m_Inertia;
}

void PhysicObject::SetVelocity(double x, double y, double z) {
    if (m_isStatic) return;

    m_velocity.x = x;
    m_velocity.y = y;
    m_velocity.z = z;
}

void PhysicObject::SetAngularVelocity(double x, double y, double z) {

    m_angularVelocity.x = x;
    m_angularVelocity.y = y;
    m_angularVelocity.z = z;
}

void PhysicObject::ResetForces()
{
    m_rotationSpeed         = glm::mat3x3(0.f);

    m_velocity              = glm::vec3(0.0f);
    m_acceleration          = glm::vec3(0.0f);
}
