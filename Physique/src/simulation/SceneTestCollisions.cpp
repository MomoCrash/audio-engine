#include "simulation/SceneTestCollisions.h"

#include "raymath.h"
#include "physics/Forces/ForceNull.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Weight.h"
#include "physics/Forces/Spring.h"
#include "physics/Forces/Impulse.h"
#include "physics/Forces/Archimedes.h"
#include "physics/FundamentalForce/Gravity.h"
#include "physics/FundamentalForce/DirectArchimede.h"
#include "physics/FundamentalForce/DragInFluid.h"

SceneTestCollisions::SceneTestCollisions() {

    //// SETTING UP THE SCENE ////
    UseDebugLayer();

    //// SETTING UP FORCES ////
    Force* weight = new Weight();
    Force* friction = new Drag(10.f);
    Force* impulse = new Impulse(25.f, { 0.f,0.0f,20.0f });
    Force* impulse2 = new Impulse(5.f, { -20.f,0.0f,0.0f });
    

    //// SETTING UP OBJECTS ////

    //PhysicObject* water = new PhysicObject("WATER", Shape::SPHERE, 5);
    ////water->SetStatic();
    //water->SetExtend({ 5.0f,5.0f,5.0f });
    //water->SetPosition({ 0.0f,-5.0f,0.0f });
    //water->SetMass(500);
    //water->SetColor({ 0,0,255,100 });
    //water->SetElement(CoefRestitution::Element::Eau);

    //AddFundamentalForce(2, new DirectArchimedes(CoefRestitution::Element::Eau, 900.0f));
    ////AddFundamentalForce(2, new DragInFluid(CoefRestitution::Element::Eau, 90.0f));

    //AddObject(water, ForceNull::Instance());


    PhysicObject* center = AddObject("Center", Shape::SPHERE, glm::vec3(-4.0f, 10.0f, -0.0f), ForceNull::Instance());
    center->SetStatic();
    center->SetMass(10);
    center->SetExtend({ 1.0f,1.0f,1.0f });
    Force* spring = new Spring(center,2.f);


    PhysicObject* ball1 = AddObject("BALL1", Shape::SPHERE, glm::vec3(-2.0f, 5.0f, -0.0f),  friction, spring,weight);
    ball1->SetMass(1.f);
    ball1->SetExtend({1.0f,1.0f,1.0f});

    PhysicObject* ball2 = AddObject("BALL2", Shape::SPHERE, glm::vec3(-4.0f, 5.0f, -0.0f), friction, spring, weight);
    ball2->SetMass(1.f);
    ball2->SetExtend({1.0f,1.0f,1.0f});

    PhysicObject* ball3 = AddObject("BALL3", Shape::SPHERE, glm::vec3(-5.f, 5.0f, -0.0f), friction, spring, weight);
    ball3->SetMass(1.f);
    ball3->SetExtend({1.0f,1.0f,1.0f});
    
    PhysicObject* ball4 = AddObject("BALL4", Shape::SPHERE, glm::vec3(-7.0f, 5.0f, -0.0f),  spring, weight);
    ball4->SetMass(1);
    ball4->SetExtend({1.0f,1.0f,1.0f});

    PhysicObject* ball5 = AddObject("BALL5", Shape::SPHERE, glm::vec3(2.0f, 5.0f, -0.0f),  spring, weight);
    ball5->SetMass(1);
    ball5->SetExtend({1.0f,1.0f,1.0f});


    //PhysicObject* ball2 = AddObject("BALL2", Shape::SPHERE, glm::vec3(0.0f, 10.0f, 10.0f),  weight, friction);
    //ball2->SetMass(100.f);
    //ball2->SetExtend({1.0f,1.0f,1.0f });


    //PhysicObject* ground = AddObject("GROUND", Shape::CUBE, glm::vec3(0.0f, -100.0f, 0.0f), ForceNull::Instance());
//ground->SetStatic();
//ground->SetExtend({ 100.0f, 100.0f, 100.0f });
}

void SceneTestCollisions::Update() {
    Scene::Update();
}

void SceneTestCollisions::FixedUpdate(double deltaTime) {
    Scene::FixedUpdate(deltaTime);
}

void SceneTestCollisions::Draw2D() {
    Scene::Draw2D();
}

void SceneTestCollisions::Draw3D() {
    Scene::Draw3D();
}
