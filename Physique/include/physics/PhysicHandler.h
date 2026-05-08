#pragma once

#include <functional>
#include <array>

#include "Simplex.h"
#include "FundamentalForce.h"
#include "physics/Object.h"

class PhysicObject;
class ThreadHandler;
class CollisionThread;

struct CollisionPoints {
    glm::vec3 PointA = glm::vec3(0.f);
    glm::vec3 PointB = glm::vec3(0.f);
    glm::vec3 Normal = glm::vec3(0.f);
    float PenetrationDepth = 0.f;
    bool HasCollision = false;
};


struct CollisionPair {
    PhysicObject* pObjectCollider;
    PhysicObject* pObjectCollided;
    CollisionPoints collisionPoint;
};

struct ForceLayer {

    int Index;
    std::vector<FundamentalForce*> Forces;

};

class PhysicHandler
{

public:

    PhysicHandler();
    ~PhysicHandler();

    void FixedUpdate(std::vector<PhysicObject*>& objects, double deltaTime);
    void AddFundamentalForce(int layer, FundamentalForce* force);

    static inline std::vector<glm::vec3> Polytope = {};

    std::vector<ForceLayer> const& GetIndirectForces() const { return m_fundamentalIndirectForces; }
    std::vector<ForceLayer> const& GetDirectForces()   const { return m_fundamentalDirectForces; }

private:

    CollisionPoints CheckCollision(PhysicObject* pObject1, PhysicObject* pObject2, double deltaTime);
    void ComputeCollision(CollisionPair& pair);
    void ComputeFriction(PhysicObject* shape, glm::dvec3 R, glm::dvec3 VR, glm::mat3x3 invI, glm::dvec3 normal, double jR, double friction);
    double ComputeEffectiveMass(PhysicObject* shape, const glm::dvec3& r, const glm::dvec3& dir, const glm::mat3& invI);

    static CollisionPoints SphereSphere(PhysicObject* pSphere1, PhysicObject* pSphere2);
    static CollisionPoints ConvexConvex(PhysicObject* pCube1, PhysicObject* pCube2);
    static CollisionPoints None(PhysicObject* pO1, PhysicObject* pO2); //Collision des elements 2D

    // For convex shapes
    /* Gilbert–Johnson–Keerthi Algorithm take inspiration on https://winter.dev/articles/gjk-algorithm */
    static glm::vec3 FindFurthestPoint(PhysicObject* mesh, const glm::vec3& direction);
    static std::array<glm::vec3, 3> Support(PhysicObject* mesh1, PhysicObject* mesh2, const glm::vec3& direction); /* base of GJK algorithm */
    static bool GJK(PhysicObject* mesh1, PhysicObject* mesh2, Simplex& simplex); /* base of GJK algorithm */
    static bool NextSimplex(Simplex& points, glm::vec3& direction);
    static bool SameDirection(const glm::vec3& direction, const glm::vec3& ao) {return glm::dot(direction, ao) > 0;}

    static bool Line(Simplex& points, glm::vec3& direction);
    static bool Triangle(Simplex& points, glm::vec3& direction);
    static bool Tetrahedron(Simplex& points, glm::vec3& direction);

    /* Expanding Polytope Algorithm take inspiration on https://winter.dev/articles/epa-algorithm */
    static CollisionPoints EPA(const Simplex& simplex, PhysicObject* colliderA, PhysicObject* colliderB);
    static std::pair<std::vector<glm::vec4>, size_t> GetFaceNormals(const std::vector<glm::vec3>& polytope,const std::vector<size_t>& faces);
    static void AddIfUniqueEdge(std::vector<std::pair<size_t, size_t>>& edges, const std::vector<size_t>& faces,size_t a,size_t b);

    // Compute barycentric coordinates (u, v, w) for
    // point p with respect to triangle (a, b, c)
    // Come from https://gamedev.stackexchange.com/questions/23743/whats-the-most-efficient-way-to-find-barycentric-coordinates
    static void Barycentric(glm::vec3 p, glm::vec3 a, glm::vec3 b, glm::vec3 c, float &u, float &v, float &w);

private:

    std::vector<CollisionPair> m_collisionPairs;
    std::function<CollisionPoints(PhysicObject*, PhysicObject*)> collisionMap[Shape::COUNT][Shape::COUNT]{

        // Circle with : Circle, Sphere, Square, Cube
        { &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex},
        // Sphere with : Circle, Sphere, Square, Cube
        { &PhysicHandler::ConvexConvex, &PhysicHandler::SphereSphere, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex},

        // Square with : Circle, Sphere, Square, Cube
        { &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex},
        // Cube with : Circle, Sphere, Square, Cube
        { &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex, &PhysicHandler::ConvexConvex}

    };

    std::vector<ForceLayer> m_fundamentalIndirectForces;
    std::vector<ForceLayer> m_fundamentalDirectForces;
    int maxLayer = 0;

    friend class ThreadHandler;
    friend class CollisionThread;
};
