#pragma once
#include "Scene.h"
#include "physics/Forces/Archimedes.h"
#include "physics/Forces/Drag.h"
#include "physics/Forces/Impulse.h"
#include "physics/Forces/Weight.h"

class ScenePopBallon final : public Scene
{

public:
    ScenePopBallon();
    ~ScenePopBallon() override = default;

    float Score = 0;

private:
    void Update() override;
    void FixedUpdate(double deltaTime) override;
    void Draw2D() override;
    void Draw3D() override;

    void SpawnBallon(int count);
    void Shoot();

    float m_maxDistanceWithPlayer = 50.0f;
    float m_minDistanceWithPlayer = 10.0f;
    double m_shootinCD   = 0.15f;
    double m_shootingDT  = 0.0f;

    int m_ballonCount   = 0;
    double m_waveCD        = 2.0f;
    double m_waveDT        = 2.0f;

    Color m_waterColor = { 0,0,255,100 };

    Force* weight = new Weight();
    Force* drag = new Drag(500.293);
    Force* implse = new Impulse(DELTA_TIME, {0, 0, 0});
    Force* archimedes = new Archimedes(1.29f);

};
