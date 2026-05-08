#pragma once

#include "Force.h"
#include "physics/PhysicObject.h"
#include "simulation/SceneBasics.h"
#include "simulation/SceneBasics.h"

// Temporary Force
class TimerForce : public Force 
{
public:
	TimerForce(float delay) : Force(), m_delay(delay) {}
	virtual ~TimerForce() override = default;

	void Update()
	{
		m_delay -= DELTA_TIME;
		if (m_delay <= 0)
			m_hasEnded = true;
	}

	// Call TimerForce::Update()
	virtual glm::vec3 GetForceApplication(PhysicObject* object) = 0;

protected:
	float m_delay;
};