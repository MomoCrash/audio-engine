#include "simulation/SceneSlope.h"

#include "raymath.h"
#include "physics/Forces/ForceNull.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Weight.h"
#include "physics/Forces/Spring.h"
#include "physics/Forces/Impulse.h"
#include "physics/FundamentalForce/DirectArchimede.h"
#include "physics/FundamentalForce/DragInFluid.h"
#include "physics/FundamentalForce/Gravity.h"
#include "simulation/BallonSceneObject.h"

SceneSlope::SceneSlope() {

    //// SETTING UP THE SCENE ////
    UseDebugLayer();

    //// SETTING UP OBJECTS ////
    ///


    PhysicObject* ground = AddObject("GROUND", Shape::CUBE, glm::vec3(0.f, 0.f, 0.0f), ForceNull::Instance());
    ground->SetExtend({5.f, 5., 5.});
    ground->SetStatic();
    ground->SetMass(1.f);
    ground->SetRotation({1, 0, 0});

    ball1 = AddObject("BALL_1", Shape::SPHERE, glm::vec3(0, 7, 0), weight, drag);
    ball1->SetExtend({1.f, 1.f, 1.f});
    ball1->SetMass(10.0f);
    ball1->SetVolume(0.5236f);

    PhysicObject* ball2 = AddObject("BALL_2", Shape::SPHERE, glm::vec3(0, -30, -25), weight, drag);
    ball2->SetExtend({5.f, 5.f, 5.f});
    ball2->SetMass(10.0f);
    ball2->SetStatic();
    ball2->SetVolume(0.5236f);

}

void SceneSlope::Shoot()
{
    Bullet* pBullet = new Bullet();
    pBullet->SetMass(1.f);
    pBullet->SetPosition(glm::vec3({ m_camera.position.x,m_camera.position.y,m_camera.position.z}));
    pBullet->SetVolume(4.0f / 3.0f * 3.14f * glm::pow(pBullet->GetExtend().x, 3));
    glm::vec3 target = { m_camera.target.x,m_camera.target.y,m_camera.target.z };
    glm::vec3 pos = { m_camera.position.x,m_camera.position.y,m_camera.position.z };
    glm::vec3 forward = glm::normalize(target - pos);
    ((Impulse*)implse)->SetForce(forward * 1000.0f);
    AddObject(pBullet, weight, drag, implse);
}

void SceneSlope::Update() {
    Scene::Update();

    if (IsKeyPressed(KEY_P)) {
        Shoot();
    }

    if (IsKeyPressed(KEY_R)) {
        ball1 = AddObject("BALL_1", Shape::SPHERE, glm::vec3(0, 7, 0), weight, drag);
        ball1->SetExtend({1.f, 1.f, 1.f});
        ball1->SetMass(10.0f);
        ball1->SetVolume(0.5236f);
    }

}

void SceneSlope::FixedUpdate(double deltaTime) {

    Scene::FixedUpdate(deltaTime);

    // PhysicObject* object = m_transforms[GetDebugItemIndex()];
    // m_camera.target = {object->GetPosition().x, object->GetPosition().y, object->GetPosition().z};
    // m_camera.position = {object->GetPosition().x + object->GetExtend().x * 4.2f, object->GetPosition().y + object->GetExtend().y * 2.0f, object->GetPosition().z + object->GetExtend().z * 4.2f};

}

void SceneSlope::Draw2D() {
    Scene::Draw2D();

    DrawRectangle(GetScreenWidth()/2.f - 10.f, GetScreenHeight()/2.0f - 1.f, 20, 2, Fade(BLACK, 0.4f));
    DrawRectangle(GetScreenWidth()/2.f - 2.f, GetScreenHeight()/2.0f - 10.f, 2, 20, Fade(BLACK, 0.4f));
}

void SceneSlope::Draw3D() {
    Scene::Draw3D();
}
