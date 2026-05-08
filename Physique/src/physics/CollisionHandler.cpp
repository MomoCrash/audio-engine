
#include "physics/CollisionHandler.h"
#include "Profiler.h"


CollisionThread::CollisionThread(glm::vec3 startPos, glm::vec3 endPos, ThreadHandler* pTHandler, PhysicHandler* pPHandler):
    m_pPhysicHandler(pPHandler), m_pCollisionHandler(pTHandler), m_topLeft(startPos), m_bottomRight(endPos), m_nextThread(std::vector<CollisionThread*>(6))
{
    m_width = endPos.x - startPos.x;
    m_height = startPos.y - endPos.y;
    m_depth = startPos.z - endPos.z;
}

bool CollisionThread::CheckIfObjectInchunk(ThreadedPhysicObject* pTObject)
{
    // Check if Object Collide With Chunk c'est des Cube c'est bon
    PhysicObject* pObject = pTObject->m_pObject;
    if (   (pObject->GetPosition().x - pObject->GetExtend().x >= m_bottomRight.x)  // trop a droite
        || (pObject->GetPosition().x + pObject->GetExtend().x <= m_topLeft.x)  // trop a gauche
        || (pObject->GetPosition().y - pObject->GetExtend().y >= m_topLeft.y)  // trop en bas
        || (pObject->GetPosition().y + pObject->GetExtend().y <= m_bottomRight.y)  // trop en haut
        || (pObject->GetPosition().z - pObject->GetExtend().z >= m_topLeft.z)  // trop derri�re
        || (pObject->GetPosition().z + pObject->GetExtend().z <= m_bottomRight.z )  // trop devant
        )
        return false;
    else
        return true;

}

void CollisionThread::AddObjectInChunk(ThreadedPhysicObject* pTObject)
{
    if (std::find(m_objectsInChunk.begin(), m_objectsInChunk.end(), pTObject) != m_objectsInChunk.end()) return;

    pTObject->m_threadCount += 1;
    m_objectsInChunk.push_back(pTObject);
}

void CollisionThread::LaunchThread()
{
    if (m_objectsInChunk.size() == 0) return;
    for (int layerIndex = 0; layerIndex <= GetPhysicMaxLayer(); layerIndex++)
    {
        for (int i = 0; i < m_objectsInChunk.size(); i++)
        {
            bool firstObjectInMultipleThread = m_objectsInChunk[i]->m_threadCount > 1;
            if (layerIndex == 0)
            {
                PROFILER_START("FORCE", "COMPUTE FORCE");
                m_objectsInChunk[i]->m_pObject->ComputeSelfForce();
                PROFILER_END("FORCE");
            }

            PROFILER_START("OTHER", "COMPUTE OTHER FORCES");
            for (int j = i + 1; j < m_objectsInChunk.size(); j++)
            {
                bool secondObjectInMultipleThread = m_objectsInChunk[i]->m_threadCount > 1;

                if (GetPhysicMaxLayer() < m_pPhysicHandler->GetIndirectForces().size()) {
                    for (FundamentalForce* force : m_pPhysicHandler->GetIndirectForces().at(layerIndex).Forces)
                    {
                        force->ApplyForce(m_objectsInChunk[i]->m_pObject, m_objectsInChunk[j]->m_pObject);
                    }
                }
                CollisionPoints point = m_pCollisionHandler->CheckCollisionPair(m_objectsInChunk[i]->m_pObject, m_objectsInChunk[j]->m_pObject);
                if (GetPhysicMaxLayer() < m_pPhysicHandler->GetDirectForces().size())
                {
                    if (point.HasCollision) {
                        for (FundamentalForce* force : m_pPhysicHandler->GetDirectForces().at(layerIndex).Forces) {
                               force->ApplyForce(m_objectsInChunk[i]->m_pObject, m_objectsInChunk[j]->m_pObject, &point);
                        }
                    }
                }
            }
            PROFILER_END("OTHER");

            if (layerIndex == GetPhysicMaxLayer())
            {
                m_objectsInChunk[i]->m_pObject->ComputeCurrentSpeed(1.0f / 60.0f);

                for (int k = 0; k < m_nextThread.size();k++)
                {
                    if (m_nextThread[k] == nullptr) continue;
                    if (m_nextThread[k]->CheckIfObjectInchunk(m_objectsInChunk[i]))
                    {
                        m_nextThread[k]->AddObjectInChunk(m_objectsInChunk[i]);
                    }
                }

                if (CheckIfObjectInchunk(m_objectsInChunk[i]) == false)
                {
                    ThreadedPhysicObject* pO = m_objectsInChunk[i];
                    pO->m_threadCount -= 1;
                    m_objectsInChunk.erase(m_objectsInChunk.begin() + i);

                    if (pO->m_threadCount == 0)
                    {
                        pO->m_pObject->Destroy();
                        delete pO;
                    }
                    i--;
                }
            }
        }
    }
}

ThreadHandler::ThreadHandler(PhysicHandler* pPhysicHandler, float totalWidth, float totalHeight, float totalDepth, float chunkWidth, float chunkHeight, float chunkDepth):
    m_pPhysicHandler(pPhysicHandler)
{
    m_chunkWidth;
    m_chunkHeight;
    m_chunkDepth;

    int m_chunkCount;

    // center in 0;0;0
    // TopLeftFront to BottomRightBehind
    m_minX = 0 - (totalWidth * 0.5f); // left
    m_minY = 0 - (totalHeight * 0.5f); //bottom
    m_minZ = 0 - (totalDepth * 0.5f); // behind

    m_maxX = 0 + (totalWidth * 0.5f); // right
    m_maxY = 0 + (totalHeight * 0.5f); // top
    m_maxZ = 0 + (totalDepth * 0.5f); // front

    m_chunkWidth = chunkWidth;
    m_chunkHeight = chunkHeight;
    m_chunkDepth = chunkDepth;

    int chunkCountInWidth = totalWidth / chunkWidth;
    int chunkCountInHeight = totalHeight / chunkHeight;
    int chunkCountInDepth = totalDepth / chunkDepth;

    m_allChunks = std::vector<std::vector<std::vector<CollisionThread*>>>(chunkCountInDepth);
    for ( int  d = 0; d < chunkCountInDepth; d++)
    {
        m_allChunks[d] = std::vector<std::vector<CollisionThread*>>(chunkCountInHeight);
        for (int h = 0; h < chunkCountInHeight; h++)
        {
            m_allChunks[d][h] = std::vector<CollisionThread*>(chunkCountInWidth);
            for (int w = 0; w < chunkCountInWidth; w++)
            {
                glm::vec3 threadTopLeft = { m_minX + m_chunkWidth * w, m_maxY - m_chunkHeight * h, m_maxZ - m_chunkDepth * d };
                glm::vec3 threadBottomRight = { threadTopLeft.x + m_chunkWidth, threadTopLeft.y - m_chunkHeight, threadTopLeft.z - m_chunkDepth };
                CollisionThread* pThread = new CollisionThread(threadTopLeft, threadBottomRight,this, m_pPhysicHandler);
                m_allChunks[d][h][w] = pThread;
                if (w > 0)
                {
                    pThread->SetLeftThread(m_allChunks[d][h][w - 1]);
                    m_allChunks[d][h][w - 1]->SetRightThread(pThread);
                }

                if (h > 0)
                {
                    pThread->SetTopThread(m_allChunks[d][h-1][w]);
                    m_allChunks[d][h-1][w]->SetBottomThread(pThread);
                }

                if (d > 0)
                {
                    pThread->SetBehindThread(m_allChunks[d - 1][h][w]);
                    m_allChunks[d-1][h][w]->SetFrontThread(pThread);
                }
            }
        }
    }
}

void ThreadHandler::FixedUpdate(double deltaTime)
{
    PROFILER_START("FUNDAMENTAL", "GLOBAL LOOP");

    for (int i = 0; i < m_allChunks.size(); i++)
        for (int j = 0; j < m_allChunks[i].size(); j++)
            for (int k = 0; k < m_allChunks[i][j].size(); k++)
                m_allChunks[i][j][k]->LaunchThread();

    PROFILER_END("FUNDAMENTAL");


}

CollisionPoints ThreadHandler::CheckCollisionPair(PhysicObject* pObj1, PhysicObject* pObj2)
{
    CollisionPoints p = m_pPhysicHandler->CheckCollision(pObj1,pObj2, 1.0f / 60.0f);
    return p;
}

void ThreadHandler::AddObject(PhysicObject* pObject)
{
    ThreadedPhysicObject* pTObject = new ThreadedPhysicObject();
    pTObject->m_pObject = pObject;
    pTObject->m_threadCount = 0;

    for (int i = 0; i < m_allChunks.size(); i++)
        for (int j = 0; j < m_allChunks[i].size(); j++)
            for (int k = 0; k < m_allChunks[i][j].size(); k++)
                if (m_allChunks[i][j][k]->CheckIfObjectInchunk(pTObject))
                    m_allChunks[i][j][k]->AddObjectInChunk(pTObject);
}

