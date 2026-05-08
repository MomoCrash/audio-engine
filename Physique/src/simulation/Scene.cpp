#include "simulation/Scene.h"

#include "raylib.h"
#include"rlgl.h"

#include "external/glfw/include/GLFW/glfw3.h"
#include "physics/Object.h"

#define _CRT_SECURE_DEPRECATE_MEMORY
#include <memory.h>

#include <iostream>

#include "Profiler.h"
#include "raymath.h"
#include "physics/PhysicObject.h"

Scene::~Scene() {

    UnloadModel(m_sphere);
    UnloadModel(m_cube);

    UnloadMaterial(m_material);

    if (m_isOpen)
        CloseWindow();        // Close window and OpenGL context
    m_isOpen = false;

}

Scene::Scene() {

    InitWindow(m_screenWidth, m_screenHeight,
        "Le Simulateur de Physique Ultime il permet de : Faire de la physique (et non pas de la chimie)");

    Mesh cube = GenMeshCube(1.f, 1.f, 1.f);
    Mesh sphere = GenMeshSphere(0.5f, 30.f, 30.f);

    GenMeshTangents(&cube);
    GenMeshTangents(&sphere);

    m_cube      =  LoadModelFromMesh(cube);
    m_sphere    =  LoadModelFromMesh(sphere);

    m_material  = LoadMaterialDefault();

    Image image = LoadImage("resources/debug.png");
    Texture2D texture = LoadTextureFromImage(image);
    m_cube.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
    m_material.maps[MATERIAL_MAP_DIFFUSE].texture = texture;
    m_sphere.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;

    m_camera.position   = { 15.0f, 15.0f, 15.0f }; // Camera position
    m_camera.target     = { 0.0f, 5.0f, 0.0f };      // Camera looking at point
    m_camera.up         = { 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    m_camera.fovy       = 80.0f;                                // Camera field-of-view Y
    m_camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

    m_projection = glm::perspective(glm::radians(45.0f), (float)m_screenHeight/(float)m_screenHeight, 0.001f, 1000.0f);

    m_drawingLayer = std::vector<std::vector<PhysicObject*>>(m_maxLayer);

    m_pThreadHandler = new ThreadHandler(&m_physicHandler, 300.0f, 300.0f, 200.0f, 8.0f, 8.0f, 8.0f);
}

void Scene::Update()
{   
    for (int i = 0; i < m_transforms.size(); i++)
    {
        if (m_transforms[i]->IsDestroyed())
        {
            PhysicObject* pObj = m_transforms[i];
            m_transforms.erase(m_transforms.begin() + i);
            m_drawingLayer[pObj->GetDrawingLayer()].erase(std::find(m_drawingLayer[pObj->GetDrawingLayer()].begin(), m_drawingLayer[pObj->GetDrawingLayer()].end(), pObj));
            delete pObj;
            i--;
        }
    }

    if (IsKeyPressed(KEY_DOWN)) {
        --m_selectedObjectIndex;
        if (m_selectedObjectIndex < 0)
            m_selectedObjectIndex = m_transforms.size()-1;
    }
    if (IsKeyPressed(KEY_UP)) {
        ++m_selectedObjectIndex %= m_transforms.size();
    }
}

void Scene::Launch() {

    if (m_isOpen)
        return;

    m_isOpen = true;

    DisableCursor();                    // Limit cursor to relative movement inside the window

    SetTargetFPS(60);                   // Set our game to run at 60 frames-per-second

    m_lastTime = glfwGetTime();

    // Main game loop
    while (!WindowShouldClose())        // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------

        UpdateCamera(&m_camera, m_cameraMode);

        PROFILER_START("UPDATE", "UPDATE");
        Update();
        PROFILER_END("UPDATE");

        double currentTime = glfwGetTime();
        m_deltaTime = currentTime - m_lastTime;
        m_accumulator += m_deltaTime;
        m_lastTime = currentTime;

        int it = 10;
        while (m_accumulator >= DELTA_TIME && it > 0) {
            m_accumulator -= DELTA_TIME;
            PROFILER_START("UPDATE", "FIXED UPDATE");
            FixedUpdate(DELTA_TIME);
            PROFILER_END("UPDATE");
            --it;
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(m_backgroundColor);

        BeginMode3D(m_camera);
        
        DrawGrid(100, 10.0f);
        
        PROFILER_START("UPDATE", "3D");
        Draw3D();
        PROFILER_END("UPDATE");

        EndMode3D();

        PROFILER_START("UPDATE", "2D");
        Draw2D();
        if (m_isDebugMode)
            DrawDebug2D();
        PROFILER_END("UPDATE");

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

}

void Scene::Stop() {
    if (m_isOpen)
        CloseWindow();        // Close window and OpenGL context
    m_isOpen = false;

}

void Scene::AddFundamentalForce(int priority, FundamentalForce *force) {
    m_physicHandler.AddFundamentalForce(priority, force);
}

void Scene::FixedUpdate(double deltaTime) {
    m_pThreadHandler->FixedUpdate(deltaTime);
    m_physicHandler.FixedUpdate(m_transforms, deltaTime);
}

void Scene::Draw2D() {
}

void Scene::DrawDebug2D() {
    const int padding = 10;
    const int lineHeight = 18;
    int x = padding;
    int y = padding;

    PhysicObject* debugObject = m_transforms[m_selectedObjectIndex];
    double mass = debugObject->GetMass();

    DrawRectangle(5, 5, 260, 160, Fade(BLACK, 0.6f));

    DrawText(debugObject->GetName().c_str(), x, y, 16, YELLOW);
    y += lineHeight + 4;

    DrawText(TextFormat("Position : %.2f %.2f %.2f",
        debugObject->GetPosition().x,
        debugObject->GetPosition().y,
        debugObject->GetPosition().z),
        x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("Rotation : %.2f %.2f %.2f",
    debugObject->GetRotation().x,
    debugObject->GetRotation().y,
    debugObject->GetRotation().z),
        x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("Velocity : %.2f %.2f %.2f",
        static_cast<float>(debugObject->GetVelocity().x),
        static_cast<float>(debugObject->GetVelocity().y),
        static_cast<float>(debugObject->GetVelocity().z)),
        x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("AVelocity : %.3f %.3f %.3f",
        debugObject->GetAngularAcceleration().x,
        debugObject->GetAngularAcceleration().y,
        debugObject->GetAngularAcceleration().z),
    x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("Speed    : %.2f",
        glm::length(debugObject->GetVelocity())),
        x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("Mass     : %.2f", mass),
        x, y, 14, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("Camera : %.2f %.2f %.2f",
        m_camera.position.x, m_camera.position.y, m_camera.position.z),
        x, y, 14, RAYWHITE);
}


void Scene::Draw3D() {

    for (int layer = 0; layer < m_drawingLayer.size(); layer++) {
        for (int i = 0; i < m_drawingLayer[layer].size(); i++) {

            Object* object = m_drawingLayer[layer][i];
            object->Update();

            Matrix matrix = {};
            glm::mat4x4 mat = glm::transpose(object->GetTransformation());
            memcpy_s(&matrix.m0, sizeof(Matrix), &mat[0][0], sizeof(glm::mat4x4));
            if (object->HasColor())
            {
                glm::u8vec4 const& color = object->GetColor();
                m_material.maps[0].color = Color(color.x, color.y, color.z, color.w);
            }
            else
                m_material.maps[0].color = m_colorsObject[(i % m_colorsObject.size())];

            DrawMesh(*object->GetMesh(), m_sphere.materials[0], matrix);
        }
    }
}

void Scene::SetWindowSize(glm::vec2 const &windowSize) {
    m_screenWidth = windowSize.x;
    m_screenHeight = windowSize.y;
}

void Scene::UseDebugLayer() {
    m_isDebugMode = true;
}
