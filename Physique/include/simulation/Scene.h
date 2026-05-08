#pragma once
#include <vector>

#include "framework.h"
#include "raylib.h"
#include "glm/vec2.hpp"
#include "physics/Force.h"
#include "physics/Object.h"
#include "physics/PhysicHandler.h"
#include "physics/PhysicObject.h"
#include "physics/CollisionHandler.h"

class Object;

class Scene {
    template<typename ... Args>
    void AddForces(PhysicObject* obj, glm::vec3 position, Args... force);
    template<typename ... Args>
    void AddForces(PhysicObject* obj, Args... force);

public:
    virtual ~Scene();

    void Launch();
    void Stop();

    void AddFundamentalForce(int priority, FundamentalForce* force);

    template<typename ... Args>
    PhysicObject* AddObject(Shape shape, glm::vec3 position, Args... force);
    template<typename ... Args>
    PhysicObject* AddObject(const char* id, Shape shape, glm::vec3 position, Args... force);

    template<typename ... Args>
    PhysicObject* AddObject(PhysicObject* obj, Args... force);

    void SetWindowSize(glm::vec2 const& windowSize);
    void UseDebugLayer();

    void SetCameraMode(CameraMode mode) { m_cameraMode = mode; };

    [[nodiscard]] int GetDebugItemIndex() const { return m_selectedObjectIndex; };
    [[nodiscard]] double GetDeltaTime() const { return m_deltaTime; };
    [[nodiscard]] Vector3 const& GetCameraPosition() const { return m_camera.position; };

    [[nodiscard]] int const& GetScreenWidth () const { return m_screenWidth;};
    [[nodiscard]] int const& GetScreenHeight() const { return m_screenHeight;};

protected:
    Scene(); /* Must be overridden to be build */

    virtual void Update();
    virtual void FixedUpdate(double deltaTime);
    virtual void Draw2D();
    virtual void Draw3D();

    PhysicHandler m_physicHandler;
    ThreadHandler* m_pThreadHandler;

    bool        m_isOpen        = { false };

    Camera3D    m_camera        = { 0 };
    int         m_screenWidth   = 1080;
    int         m_screenHeight  = 720;

    double       m_lastTime      = 0.0f;
    double       m_deltaTime     = 0.0f;
    double       m_accumulator   = 0.0f;

    int          m_maxLayer = 10;

    std::vector<PhysicObject*> m_transforms;
    std::vector<std::vector<PhysicObject*>> m_drawingLayer;
    std::vector<Force*> m_forceInScene;

    Color       m_backgroundColor = {74, 158, 122, 255};
    std::vector<Color> m_colorsObject =
    {
        {235, 120, 82, 255},
        {82, 180, 235, 255},
        {120, 235, 82, 255},
        {235, 82, 200, 255},
        {255, 220, 120, 255},
        {120, 255, 220, 255},
        {180, 120, 255, 255},
        {255, 120, 120, 255},
        {120, 180, 255, 255},
        {180, 255, 120, 255},
        {255, 180, 120, 255},
        {120, 255, 180, 255},
        {200, 200, 255, 255},
        {255, 200, 200, 255},
        {200, 255, 200, 255},
        {255, 255, 120, 255},
        {120, 255, 255, 255},
        {255, 120, 255, 255},
        {180, 180, 180, 255},
        {90, 160, 255, 255}
    };

private:
    int         m_selectedObjectIndex = 0;
    Model        m_cube;
    Model        m_sphere;

    Material    m_material;
    Matrix      m_memoryBuffer = { 0.0f };
    CameraMode  m_cameraMode = CameraMode::CAMERA_FREE;
    glm::mat4x4 m_projection;

    //////// DEBUG /////////
    bool m_isDebugMode = false;
    void DrawDebug2D();

};

template<typename ... Args>
void Scene::AddForces(PhysicObject* obj, glm::vec3 position, Args... force) {
    obj->SetPosition(position);
    Scene::AddForces(obj, force...);
}

template<typename ... Args>
void Scene::AddForces(PhysicObject* obj, Args... force) {
    auto forces = { force... };
    for (auto p : forces) {
        obj->AddForce(p);
    }

    switch (obj->GetShape()) {
        case CUBE:
            obj->SetMesh(m_cube.meshes);
            break;
        case SPHERE:
            obj->SetMesh(m_sphere.meshes);
            break;
        default: break;
    }

    m_transforms.push_back(obj);
    m_drawingLayer[obj->GetDrawingLayer()].push_back(obj);
    m_pThreadHandler->AddObject(obj);
}

template<typename ... Args>
PhysicObject* Scene::AddObject(Shape shape, glm::vec3 position, Args... force) {
    PhysicObject* obj = new PhysicObject(shape);
    Scene::AddForces(obj, position, force...);
    return obj;
}

template<typename ... Args>
PhysicObject * Scene::AddObject(const char* id, Shape shape, glm::vec3 position, Args... force) {
    PhysicObject* obj = new PhysicObject(id, shape);
    Scene::AddForces(obj, position, force...);
    return obj;
}

template<typename ... Args>
PhysicObject* Scene::AddObject(PhysicObject* obj, Args... force) {
    Scene::AddForces(obj, force...);
    return obj;
}