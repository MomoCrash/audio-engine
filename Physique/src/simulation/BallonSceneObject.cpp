#include "simulation/BallonSceneObject.h"

#include "simulation/Scene.h"
#include "simulation/ScenePopBallon.h"

void Ballon::OnCollision(PhysicObject* other, double deltaTime)
{
	PhysicObject::OnCollision(other, deltaTime);

	if (other->GetName() == "Bullet")
		SetPosition({500, 500, 500});

	m_scene->Score += (maxTime - time) * 10.;
}

void Ballon::Update() {
	PhysicObject::Update();
	time += m_scene->GetDeltaTime();
}

void Bullet::OnCollision(PhysicObject* other, double deltaTime)
{
	PhysicObject::OnCollision(other, deltaTime);

	// if (other->GetName() == "Ballon")
	// 	other->Destroy();
}

void Bullet::ComputePosition(double deltaTime)
{
	PhysicObject::ComputePosition(deltaTime);
	// delete if position trop loin
}
