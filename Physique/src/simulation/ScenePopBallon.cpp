#include "simulation/ScenePopBallon.h"
#include "simulation/BallonSceneObject.h"
#include <cstdlib>
#include <ctime>

#include "physics/Forces/ForceNull.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Weight.h"
#include "physics/Forces/Spring.h"
#include "physics/Forces/Impulse.h"
#include "physics/Forces/Archimedes.h"
#include "physics/FundamentalForce/DirectArchimede.h"
#include "physics/FundamentalForce/DragInFluid.h"

ScenePopBallon::ScenePopBallon() : Scene()
{

    // PhysicObject* water = new PhysicObject("WATER", Shape::CUBE,5);
    // water->SetStatic();
    // water->SetExtend({ 20,20,20 });
    // water->SetPosition({ 0.0f,-10.0f,0.0f });
    // water->SetMass(50.0f);
    // water->SetElasticity(0.0f);
    // water->SetElement(CoefRestitution::Element::Eau);
    // water->SetColor({ 0,0,255,100 });
    //
    // AddObject(water, ForceNull::Instance());
    //AddFundamentalForce(1,new DirectArchimedes());
    // AddFundamentalForce(1,new DragInFluid(CoefRestitution::Element::Eau, 900.0f));

    srand(NULL);

    SpawnBallon(1);
}

void ScenePopBallon::Update()
{
    Scene::Update();
    m_shootingDT -= Scene::m_deltaTime;
    m_waveDT += Scene::m_deltaTime;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && m_shootingDT <= 0.0f)
    {
        m_shootingDT = m_shootinCD;
        Shoot();
    }

    if (m_waveDT >= m_waveCD)
    {
        m_waveDT = 0.0f;
        SpawnBallon(1);
    }

}

void ScenePopBallon::FixedUpdate(double deltaTime)
{
    Scene::FixedUpdate(deltaTime);
}

void ScenePopBallon::Draw2D()
{
    Scene::Draw2D();

    DrawRectangle(5, 5, 200, 25, Fade(BLACK, 0.6f));

    DrawText(TextFormat("Points : %.f", Score), 10, 10, 16, YELLOW);

    DrawRectangle(GetScreenWidth()/2.f - 10.f, GetScreenHeight()/2.0f - 1.f, 20, 2, Fade(BLACK, 0.4f));
    DrawRectangle(GetScreenWidth()/2.f - 2.f, GetScreenHeight()/2.0f - 10.f, 2, 20, Fade(BLACK, 0.4f));

}

void ScenePopBallon::Draw3D()
{
    Scene::Draw3D();
}

void ScenePopBallon::Shoot()
{
    Bullet* pBullet = new Bullet();
    pBullet->SetMass(1.f);
    pBullet->SetPosition(glm::vec3({ m_camera.position.x,m_camera.position.y,m_camera.position.z}));
    pBullet->SetVolume(4.0f / 3.0f * 3.14f * glm::pow(pBullet->GetExtend().x, 3));
    glm::vec3 target = { m_camera.target.x,m_camera.target.y,m_camera.target.z };
    glm::vec3 pos = { m_camera.position.x,m_camera.position.y,m_camera.position.z };
    glm::vec3 forward = glm::normalize(target - pos);
    ((Impulse*)implse)->SetForce(forward * 3000.0f);
    AddObject(pBullet, weight, drag, implse);
}


void ScenePopBallon::SpawnBallon(int count)
{
    for (int i = 0; i < count; i++)
    {
        int colorID = std::rand() % (m_colorsObject.size() + 1);
        Ballon* pBallon = new Ballon(colorID, this);
        pBallon->SetMass(0.020f);
        pBallon->SetVolume(0.0160f);
        int randRange = ((std::rand() % 200) - 100);

        float posX = static_cast<float>(std::rand() % static_cast<int>((m_camera.position.x + m_maxDistanceWithPlayer) + (m_camera.position.x - m_maxDistanceWithPlayer) + 1));
        float posY = static_cast<float>(std::rand() % static_cast<int>((m_camera.position.y + m_maxDistanceWithPlayer) + (m_camera.position.y - m_maxDistanceWithPlayer) + 1));
        float posZ = static_cast<float>(std::rand() % static_cast<int>((m_camera.position.z + m_maxDistanceWithPlayer) + (m_camera.position.z - m_maxDistanceWithPlayer) + 1));
        if (posX >= m_camera.position.x && posX <= m_camera.position.x + m_minDistanceWithPlayer)
            posX += m_minDistanceWithPlayer;
        if (posX <= m_camera.position.x && posX >= m_camera.position.x - m_minDistanceWithPlayer)
            posX -= m_minDistanceWithPlayer;

        if (posY >= m_camera.position.y && posY <= m_camera.position.y + m_minDistanceWithPlayer)
            posY += m_minDistanceWithPlayer;
        if (posY <= m_camera.position.y && posY >= m_camera.position.y - m_minDistanceWithPlayer)
            posY -= m_minDistanceWithPlayer;

        if (posZ >= m_camera.position.z && posZ <= m_camera.position.z + m_minDistanceWithPlayer)
            posZ += m_minDistanceWithPlayer;
        if (posZ <= m_camera.position.z && posZ >= m_camera.position.z - m_minDistanceWithPlayer)
            posZ -= m_minDistanceWithPlayer;

        pBallon->SetPosition({ posX,posY,posZ });
        AddObject(pBallon, weight, archimedes, drag);
    }
}
