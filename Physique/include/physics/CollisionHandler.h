
#pragma once

#include "physics/PhysicObject.h"
#include "physics/PhysicHandler.h"

#include <vector>
#include <thread>
#include <mutex>

class ThreadHandler;

struct ThreadedPhysicObject
{
	PhysicObject* m_pObject;
	int m_threadCount;
};

struct ObjectToMove
{
	ThreadedPhysicObject* pObject;
	int m_chunkdest;
	bool m_removeFromOriginThread;
};

class CollisionThread
{
public:
	CollisionThread(glm::vec3 startPos, glm::vec3 endPos, ThreadHandler* pTHandler, PhysicHandler* pPHandler);
	bool CheckIfObjectInchunk(ThreadedPhysicObject* pObject);
	void AddObjectInChunk(ThreadedPhysicObject* pObject);
	void LaunchThread();

	void SetLeftThread(CollisionThread* pThread) { m_nextThread[0] = pThread;} 
	void SetRightThread(CollisionThread* pThread) { m_nextThread[1] = pThread;} 
	void SetTopThread(CollisionThread* pThread) { m_nextThread[2] = pThread;} 
	void SetBottomThread(CollisionThread* pThread) { m_nextThread[3] = pThread;} 
	void SetFrontThread(CollisionThread* pThread) { m_nextThread[4] = pThread;} 
	void SetBehindThread(CollisionThread* pThread) { m_nextThread[5] = pThread; }

private:
    int GetPhysicMaxLayer() { return m_pPhysicHandler->maxLayer; }

	ThreadHandler* m_pCollisionHandler;
	PhysicHandler* m_pPhysicHandler;

	std::vector<ThreadedPhysicObject*> m_objectsInChunk;
	std::vector<CollisionThread*> m_nextThread; // Thread ID in CollisionHandler 0-Left,1-Right,2-Down,3-Up, 4- Front, 5-Behind
	std::vector<ObjectToMove*> m_objectToPutOnAnotherThread;

	int m_idInThreadList;

	glm::vec3 m_topLeft; // x-, y+, z+
	glm::vec3 m_bottomRight; // x+, y-, z-

	float m_width;
	float m_height;
	float m_depth;
};


class ThreadHandler
{
	// Size of Chunk
public:
	ThreadHandler(PhysicHandler* pPhysicHandler, float totalWidth, float totalHeight, float totalDepth, float chunkWidth, float chunkHeight, float chunkDepth);

	void FixedUpdate(double deltaTime);
	CollisionPoints CheckCollisionPair(PhysicObject* pObj1, PhysicObject* pObj2);
	void AddObject(PhysicObject* pObject);

private:
	void GenerateChunks(); // chunk W/H + Chunk Count

private:
	PhysicHandler* m_pPhysicHandler;
	double m_minX, m_maxX;
	double m_minY, m_maxY;
	double m_minZ, m_maxZ;

	double m_chunkWidth;
	double m_chunkHeight;
	double m_chunkDepth;

	int m_chunkCount;

	std::vector<std::vector<std::vector<CollisionThread*>>> m_allChunks;
};
