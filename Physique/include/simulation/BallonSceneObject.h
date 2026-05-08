#pragma once

#include "physics/PhysicObject.h"

class ScenePopBallon;

class Ballon : public PhysicObject
{
public:
	Ballon(int ballonColorId, ScenePopBallon* scene) : PhysicObject("Ballon", Shape::SPHERE), m_scene(scene), m_colorID(ballonColorId) {}
	~Ballon() = default;

	virtual void OnCollision(PhysicObject* other, double deltaTime) override;
	void Update() override;

	int GetColorID() const { return m_colorID; }


private:
	ScenePopBallon* m_scene;
	int m_colorID;

	double maxTime = 10;
	double time = 0;
};

class Bullet : public PhysicObject
{
public:
	Bullet() : PhysicObject("Bullet", Shape::SPHERE) {}
	~Bullet() = default;

	virtual void OnCollision(PhysicObject* other, double deltaTime) override;
	void ComputePosition(double deltaTime) override;

};