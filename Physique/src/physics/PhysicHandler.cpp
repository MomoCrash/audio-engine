#include "physics/PhysicHandler.h"

#include <iostream>

#include "physics/PhysicObject.h"
#include "physics/CollisionHandler.h"
#include "framework.h"

PhysicHandler::PhysicHandler() {}
PhysicHandler::~PhysicHandler() {}

void PhysicHandler::FixedUpdate(std::vector<PhysicObject*>& objects, double deltaTime)
{
    for (auto& pair : m_collisionPairs)
    {
        ComputeCollision(pair);
    }
    m_collisionPairs.clear();

    for (int i = 0; i < objects.size(); i++)
    {
        objects[i]->ComputePosition(deltaTime);
    }

}

void PhysicHandler::ComputeCollision(CollisionPair& pair)
{
    PhysicObject* shape1 = pair.pObjectCollider;
    PhysicObject* shape2 = pair.pObjectCollided;
    CollisionPoints point = pair.collisionPoint;

    shape1->OnCollision(shape2, DELTA_TIME);
    shape2->OnCollision(shape1, DELTA_TIME);

    glm::dvec3 normal = glm::dvec3{point.Normal.x, point.Normal.y, point.Normal.z};

    double IMass1 = shape1->IsStatic() ? 0.0 : 1.0 / shape1->GetMass();
    double IMass2 = shape2->IsStatic() ? 0.0 : 1.0 / shape2->GetMass();

    glm::dmat3x3 IInv1 = shape1->IsStatic() ? glm::dmat3x3(0.0) : glm::inverse(shape1->GetInertia());
    glm::dmat3x3 IInv2 = shape2->IsStatic() ? glm::dmat3x3(0.0) : glm::inverse(shape2->GetInertia());

    double coef = CoefRestitution::GetCoef(shape1->GetElement(), shape2->GetElement());

    glm::dvec3 R1 = point.PointA - shape1->GetPosition();
    glm::dvec3 R2 = point.PointB - shape2->GetPosition();

    glm::dvec3 VP1 = shape1->GetVelocity() + glm::cross(shape1->GetAngularVelocity(), R1);
    glm::dvec3 VP2 = shape2->GetVelocity() + glm::cross(shape2->GetAngularVelocity(), R2);
    glm::dvec3 VR = VP2 - VP1;

    double jRDenom =
        IMass1 + IMass2 +
        glm::dot(
            glm::cross(IInv1 * glm::cross(R1, normal), R1) +
            glm::cross(IInv2 * glm::cross(R2, normal), R2),
            normal
        );

    double relVelAlongNormal = glm::dot(VR, normal);

    // Early exit if objects separating
    if (relVelAlongNormal > 0.0)
        return;

    double jR = (-(1.0 + coef) * relVelAlongNormal) / jRDenom;

    // Apply impulse only to non-static objects
    if (!shape1->IsStatic()) {
        glm::dvec3 newAngularA = shape1->GetAngularVelocity() + jR * IInv1 * glm::cross(R1, normal);
        shape1->SetAngularVelocity(newAngularA);

        glm::dvec3 directionA = shape1->GetVelocity() - (jR / shape1->GetMass() * normal);
        shape1->SetVelocity(directionA);
    }

    if (!shape2->IsStatic()) {
        glm::dvec3 newAngularB = shape2->GetAngularVelocity() - jR * IInv2 * glm::cross(R2, normal);
        shape2->SetAngularVelocity(newAngularB);

        glm::dvec3 directionB = shape2->GetVelocity() + (jR / shape2->GetMass() * normal);
        shape2->SetVelocity(directionB);
    }

    // On recalcul VR avec les nouvelles valeurs
    VP1 = shape1->GetVelocity() + glm::cross(shape1->GetAngularVelocity(), R1);
    VP2 = shape2->GetVelocity() + glm::cross(shape2->GetAngularVelocity(), R2);
    VR = VP2 - VP1;

    ComputeFriction(shape1, R1, VR, IInv1, normal, jR, coef);
    ComputeFriction(shape2, R2, VR, IInv2, normal, jR, coef);

}

void PhysicHandler::ComputeFriction(PhysicObject* shape, glm::dvec3 R, glm::dvec3 VR, glm::mat3x3 invI, glm::dvec3 normal, double jR, double friction) {

    double dotVRN = glm::dot(VR, normal);

    // 2. tangent direction
    glm::dvec3 tangent = glm::vec3(0.f);

    if (abs(dotVRN) > 1e-5) {
        tangent = (VR - dotVRN * normal);
    }

    double len = glm::length(tangent);
    if (len < 1e-8)
        return;

    tangent /= len;

    // https://ricefields.me/2024/10/11/intro-to-physics-simulation.html
    // https://box2d.org/files/ErinCatto_SequentialImpulses_GDC2006.pdf
    double js = friction * jR;
    double jd = friction;
    double effectiveMass = ComputeEffectiveMass(shape, R, tangent, invI);

    double vt = glm::dot(VR, tangent);

    double jt = -vt * effectiveMass;

    double sjF = 0;
    glm::dvec3 jF = glm::vec3(0.f);
    if (abs(jt) <= js)
        sjF = jt;
    else
        sjF = -jd * jR * glm::sign(vt);

    jF = sjF * tangent;

    // Apply impulse only to non-static objects
    if (!shape->IsStatic()) {
        glm::dvec3 v = invI * glm::cross(R, jF);
        shape->SetAngularVelocity(shape->GetAngularVelocity() + v);

        glm::dvec3 directionA = shape->GetVelocity() - (jF / shape->GetMass());
        shape->SetVelocity(directionA);
        Polytope = {directionA, tangent};
    }

}

double PhysicHandler::ComputeEffectiveMass(PhysicObject *shape, const glm::dvec3 &r, const glm::dvec3 &dir,
    const glm::mat3 &invI)
{
    double invMass = 1.0 / shape->GetMass();

    glm::dvec3 rxDir = glm::cross(r, dir);
    glm::dvec3 invI_term = invI * rxDir;
    glm::dvec3 cross_term = glm::cross(invI_term, r);

    double k = invMass + glm::dot(cross_term, dir);

    if (k < 1e-8)
        return 0.0;

    return 1.0 / k;
}

void PhysicHandler::AddFundamentalForce(int layer, FundamentalForce *force) {
    assert(layer >= 0); // Must be positive

    switch (force->GetForceType()) {
        case ForceType::INDIRECT:
            if (layer >= m_fundamentalIndirectForces.size()) m_fundamentalIndirectForces.resize(layer + 1);
            m_fundamentalIndirectForces.at(layer).Forces.push_back(force);
            break;
        case ForceType::DIRECT:
            if (layer >= m_fundamentalDirectForces.size()) m_fundamentalDirectForces.resize(layer + 1);
            m_fundamentalDirectForces.at(layer).Forces.push_back(force);
            break;
        default: break;
    }

    if (layer > maxLayer) {
        maxLayer = layer;
    }
}

CollisionPoints PhysicHandler::CheckCollision(PhysicObject* pObject1, PhysicObject* pObject2, double deltaTime)
{
    for (int i = 0; i < m_collisionPairs.size(); i++)
        if (m_collisionPairs[i].pObjectCollider == pObject1 && m_collisionPairs[i].pObjectCollided == pObject2)
            return m_collisionPairs[i].collisionPoint;

    CollisionPoints p = collisionMap[pObject1->GetShape()][pObject2->GetShape()](pObject1, pObject2);

   if (p.HasCollision)
   {
       m_collisionPairs.emplace_back(pObject1, pObject2, p);
        return p;
   }
   return p;

}

CollisionPoints PhysicHandler::SphereSphere(PhysicObject* pSphere1, PhysicObject* pSphere2)
{

    glm::vec3 center1 = pSphere1->GetPosition();
    glm::vec3 center2 = pSphere2->GetPosition();

    glm::vec3 AB = center1 - center2;
    float d2 = glm::length(AB);

    float radiiA = pSphere1->GetExtend().x;
    float radiiB = pSphere2->GetExtend().x;
    float radiiSum = radiiA + radiiB;

    CollisionPoints points {};
    points.HasCollision = d2 <= radiiSum;

    if (points.HasCollision) {

        glm::vec3 normalize = glm::normalize(AB);

        glm::vec3 pointA = center1 - normalize * radiiA;
        glm::vec3 pointB = center2 + normalize * radiiB;

        points.PointA = pointA;
        points.PointB = pointB;

        points.Normal = -normalize;

        points.PenetrationDepth = radiiSum - d2;;

    }
    return points;
}

CollisionPoints PhysicHandler::ConvexConvex(PhysicObject *pCube1, PhysicObject *pCube2) {

    PROFILER_START("EPA", "EPA");
    CollisionPoints p = {};
    if (Simplex s = {}; GJK(pCube1, pCube2, s)) {
        p = EPA(s, pCube1, pCube2);
        PROFILER_END("EPA");
        return p;
    }
    PROFILER_END("EPA");
    return p;

}

glm::vec3 PhysicHandler::FindFurthestPoint(PhysicObject* mesh, const glm::vec3 &direction) {

    float maxDot = -std::numeric_limits<float>::infinity();
    glm::vec3 bestS;

    // On cherche le vecteur qui va le plus dans la meme direction que notre direction sur la forme
    for (int i = 0; i < mesh->GetMesh()->vertexCount; i++) {

        int idx = i * 3;
        glm::vec4 support = glm::vec4(mesh->GetMesh()->vertices[idx], mesh->GetMesh()->vertices[idx+1], mesh->GetMesh()->vertices[idx+2], 1.0f);
        support = mesh->GetTransformation() * support;
        float d = glm::dot(glm::vec3(support), direction);
        if (d > maxDot) {
            maxDot = d;
            bestS = support;
        }

    }

    return bestS;
}

std::array<glm::vec3, 3> PhysicHandler::Support(PhysicObject *mesh1, PhysicObject* mesh2, const glm::vec3 &direction) {

    glm::vec3 supportA = FindFurthestPoint(mesh1, direction) ;
    glm::vec3 supportB = FindFurthestPoint(mesh2, -direction);

    return {
        supportA - supportB,
        supportA,
        supportB
    };

}

bool PhysicHandler::GJK(PhysicObject *pCube1, PhysicObject *pCube2, Simplex &simplex) {

    glm::vec3 direction = glm::vec3(1.f, 0.f, 0.f);

    auto SupportResult = Support(pCube1, pCube2, direction);
    glm::vec3 support = SupportResult[0];

    simplex.push_front(support);

    direction = -support;

    int maxIteration = 64;
    while (maxIteration > 0) {
        SupportResult = Support(pCube1, pCube2, direction);
        support = SupportResult[0];

        if (dot(support, direction) <= 0) {
            return false; // no collision
        }

        simplex.push_front(support);
        simplex.push_supportA(SupportResult[1]);
        simplex.push_supportB(SupportResult[2]);

        if (NextSimplex(simplex, direction)) {
            return true;
        }
        --maxIteration;
    }

    return false;
}

bool PhysicHandler::NextSimplex(Simplex &points, glm::vec3 &direction)
{
    switch (points.size()) {
        case 2: return Line       (points, direction);
        case 3: return Triangle   (points, direction);
        case 4: return Tetrahedron(points, direction);
    }

    // never should be here
    return false;
}

bool PhysicHandler::Line(Simplex &points, glm::vec3 &direction) {
    glm::vec3 a = points[0];
    glm::vec3 b = points[1];

    glm::vec3 ab = b - a;
    glm::vec3 ao =   - a;

    if (SameDirection(ab, ao)) {
        direction = glm::cross(glm::cross(ab, ao), ab);
    }

    else {
        points = { a };
        direction = ao;
    }

    return false;
}

bool PhysicHandler::Triangle(Simplex &points, glm::vec3 &direction) {

    glm::vec3 a = points[0];
    glm::vec3 b = points[1];
    glm::vec3 c = points[2];

    glm::vec3 ab = b - a;
    glm::vec3 ac = c - a;
    glm::vec3 ao =   - a;

    glm::vec3 abc = glm::cross(ab, ac);

    if (SameDirection(glm::cross(abc, ac), ao)) {
        if (SameDirection(ac, ao)) {
            points = { a, c };
            direction = glm::cross(glm::cross(ac, ao), ac);
        }

        else {
            return Line(points = { a, b }, direction);
        }
    }

    else {
        if (SameDirection(glm::cross(ab, abc), ao)) {
            return Line(points = { a, b }, direction);
        }

        else {
            if (SameDirection(abc, ao)) {
                direction = abc;
            }

            else {
                points = { a, c, b };
                direction = -abc;
            }
        }
    }

    return false;

}

bool PhysicHandler::Tetrahedron(Simplex &points, glm::vec3 &direction) {
    glm::vec3 a = points[0];
    glm::vec3 b = points[1];
    glm::vec3 c = points[2];
    glm::vec3 d = points[3];

    glm::vec3 ab = b - a;
    glm::vec3 ac = c - a;
    glm::vec3 ad = d - a;
    glm::vec3 ao =   - a;

    glm::vec3 abc = cross(ab, ac);
    glm::vec3 acd = cross(ac, ad);
    glm::vec3 adb = cross(ad, ab);

    if (SameDirection(abc, ao)) {
        return Triangle(points = { a, b, c }, direction);
    }

    if (SameDirection(acd, ao)) {
        return Triangle(points = { a, c, d }, direction);
    }

    if (SameDirection(adb, ao)) {
        return Triangle(points = { a, d, b }, direction);
    }

    return true;
}

CollisionPoints PhysicHandler::EPA(const Simplex &simplex, PhysicObject *colliderA,
    PhysicObject *colliderB) {

    std::vector<glm::vec3> polytope(simplex.begin(), simplex.end());
    std::vector<glm::vec3> supportA(simplex.SupportA.begin(), simplex.SupportA.end());
    std::vector<glm::vec3> supportB(simplex.SupportB.begin(), simplex.SupportB.end());
    std::vector<size_t> faces = {
        0, 1, 2,
        0, 3, 1,
        0, 2, 3,
        1, 3, 2
    };

    // list: vec4(normal, distance), index: min distance
    auto [normals, minFace] = GetFaceNormals(polytope, faces);

    glm::vec3  minNormal;
    float minDistance = std::numeric_limits<float>::max();
    int maxIteration = 32;
    while (minDistance == std::numeric_limits<float>::max() && maxIteration > 0) {
        maxIteration--;
        minNormal   = glm::vec3(normals[minFace].x, normals[minFace].y, normals[minFace].z);
        minDistance = normals[minFace].w;

        auto SupportPoints = Support(colliderA, colliderB, minNormal);
        glm::vec3 support = SupportPoints[0];
        float sDistance = dot(minNormal, support);

        if (abs(sDistance - minDistance) > 0.001f) {
            minDistance = std::numeric_limits<float>::max();
            std::vector<std::pair<size_t, size_t>> uniqueEdges;

            for (size_t i = 0; i < normals.size(); i++) {
                if (SameDirection(normals[i], support)) {
                    size_t f = i * 3;

                    AddIfUniqueEdge(uniqueEdges, faces, f,     f + 1);
                    AddIfUniqueEdge(uniqueEdges, faces, f + 1, f + 2);
                    AddIfUniqueEdge(uniqueEdges, faces, f + 2, f    );

                    faces[f + 2] = faces.back(); faces.pop_back();
                    faces[f + 1] = faces.back(); faces.pop_back();
                    faces[f    ] = faces.back(); faces.pop_back();

                    normals[i] = normals.back(); // pop-erase
                    normals.pop_back();

                    i--;
                }
            }

            std::vector<size_t> newFaces;
            for (auto [edgeIndex1, edgeIndex2] : uniqueEdges) {
                newFaces.push_back(edgeIndex1);
                newFaces.push_back(edgeIndex2);
                newFaces.push_back(polytope.size());
            }

            polytope.push_back(support);
            supportA.push_back(SupportPoints[1]);
            supportB.push_back(SupportPoints[2]);

            auto [newNormals, newMinFace] = GetFaceNormals(polytope, newFaces);

            float oldMinDistance = std::numeric_limits<float>::max();
            for (size_t i = 0; i < normals.size(); i++) {
                if (normals[i].w < oldMinDistance) {
                    oldMinDistance = normals[i].w;
                    minFace = i;
                }
            }

            if (newMinFace >= newNormals.size()) {
                break;
            }

            if (newNormals[newMinFace].w < oldMinDistance) {
                minFace = newMinFace + normals.size();
            }

            faces  .insert(faces  .end(), newFaces  .begin(), newFaces  .end());
            normals.insert(normals.end(), newNormals.begin(), newNormals.end());
        }
    }

    if (minDistance == std::numeric_limits<float>::max())
    {
        CollisionPoints fail;
        fail.HasCollision = false;
        return fail;
    }

    CollisionPoints points;

    if (faces.size() > 0) {
        // get indices of
        size_t closestPointIndices = minFace * 3;
        size_t i0 = faces[closestPointIndices];
        size_t i1 = faces[closestPointIndices + 1];
        size_t i2 = faces[closestPointIndices + 2];

        // get points around the collision
        glm::vec3 v0 = polytope[i0];
        glm::vec3 v1 = polytope[i1];
        glm::vec3 v2 = polytope[i2];

        // Project origin onto the triangle plane
        glm::vec3 closestPoint = v0 + minNormal * minDistance;

        float v, w, u;
        Barycentric(closestPoint, v0, v1, v2, u, v, w);

        // Interpolate support points using barycentric coordinates
        glm::vec3 pointA = u * supportA[i0] + v * supportA[i1] + w * supportA[i2];
        glm::vec3 pointB = u * supportB[i0] + v * supportB[i1] + w * supportB[i2];

        points.PointA = pointA;
        points.PointB = pointB;

        Polytope = {points.PointA, points.PointB};

    }

    points.Normal = minNormal;
    points.PenetrationDepth = minDistance + 0.001f;
    points.HasCollision = true;

    return points;

}

std::pair<std::vector<glm::vec4>, size_t> PhysicHandler::GetFaceNormals(const std::vector<glm::vec3> &polytope,
    const std::vector<size_t> &faces) {
    std::vector<glm::vec4> normals;
    size_t minTriangle = 0;
    float  minDistance = std::numeric_limits<float>::max();

    for (size_t i = 0; i < faces.size(); i += 3) {
        glm::vec3 a = polytope[faces[i    ]];
        glm::vec3 b = polytope[faces[i + 1]];
        glm::vec3 c = polytope[faces[i + 2]];

       glm:: vec3 normal = glm::normalize(cross(b - a, c - a));
        float distance = dot(normal, a);

        if (distance < 0) {
            normal   *= -1;
            distance *= -1;
        }

        normals.emplace_back(normal, distance);

        if (distance < minDistance) {
            minTriangle = i / 3;
            minDistance = distance;
        }
    }

    return { normals, minTriangle };
}

void PhysicHandler::AddIfUniqueEdge(std::vector<std::pair<size_t, size_t>> &edges, const std::vector<size_t> &faces,
size_t a, size_t b)     {
    auto reverse = std::find(                       //      0--<--3
        edges.begin(),                              //     / \ B /   A: 2-0
        edges.end(),                                //    / A \ /    B: 0-2
        std::make_pair(faces[b], faces[a]) //   1-->--2
    );

    if (reverse != edges.end()) {
        edges.erase(reverse);
    }

    else {
        edges.emplace_back(faces[a], faces[b]);
    }
}

void PhysicHandler::Barycentric(glm::vec3 p, glm::vec3 a, glm::vec3 b, glm::vec3 c, float &u, float &v, float &w) {
    glm::vec3 v0 = b - a, v1 = c - a, v2 = p - a;
    float d00 = glm::dot(v0, v0);
    float d01 = glm::dot(v0, v1);
    float d11 = glm::dot(v1, v1);
    float d20 = glm::dot(v2, v0);
    float d21 = glm::dot(v2, v1);
    float denom = d00 * d11 - d01 * d01;
    v = (d11 * d20 - d01 * d21) / denom;
    w = (d00 * d21 - d01 * d20) / denom;
    u = 1.0f - v - w;
}

CollisionPoints PhysicHandler::None(PhysicObject* pO1, PhysicObject* pO2)
{
    return {};
}
