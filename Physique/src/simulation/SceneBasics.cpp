#include "simulation/SceneBasics.h"

#include "raymath.h"
#include "physics/Forces/ForceNull.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Weight.h"
#include "physics/Forces/Spring.h"
#include "physics/Forces/Impulse.h"
#include "physics/FundamentalForce/Gravity.h"

SceneBasics::SceneBasics() {

    //// SETTING UP THE SCENE ////
    UseDebugLayer();

    //// SETTING UP FORCES ////
    Force* weight = new Weight();
    Force* friction = new Drag(10.f);
    Force* impulse = new Impulse(0.1f, { 3000.f,10.0f,0.0f });

    //// SETTING UP OBJECTS ////
    PhysicObject* wallA = AddObject("TOP_CUBE", Shape::CUBE, glm::vec3(-15.0f, 0.0f, 0.0f), ForceNull::Instance());
    wallA->SetStatic();
    wallA->SetMass(1.0f);
    wallA->SetExtend({1, 50, 10});

    PhysicObject* wallB = AddObject("TOP_CUBE", Shape::CUBE, glm::vec3(15.0f, 0.0f, 0.0f), ForceNull::Instance());
    wallB->SetStatic();
    wallB->SetMass(1.0f);
    wallB->SetExtend({1, 50, 10});

    PhysicObject* ball = AddObject("SPHERE", Shape::SPHERE, glm::vec3(0.0f, 50.0f, 0.0f), weight, impulse, friction);
    ball->SetMass(10.f);
}

void SceneBasics::Update() {
    Scene::Update();
}

void SceneBasics::FixedUpdate(double deltaTime) {
    Scene::FixedUpdate(deltaTime);
}

void SceneBasics::Draw2D() {
    Scene::Draw2D();
}

void SceneBasics::Draw3D() {
    Scene::Draw3D();
}
