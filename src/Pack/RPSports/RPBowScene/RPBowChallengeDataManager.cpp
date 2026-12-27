#include <Pack/RPSports/RPBowScene/RPBowChallengeDataManager.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

void RPBowChallengeDataManager::initialize(ObstacleDataHeader* pData) {
    header = pData;
    unkPtr_0xC = reinterpret_cast<void*>(pData->offset_28 + reinterpret_cast<u32>(pData));
    dataPtr = reinterpret_cast<ObstacleSet*>(pData->setsOffset +
                                           reinterpret_cast<u32>(pData));
    unk_14 = 0;
    obstacles = new ObstacleInstance[48];
    for (int i = 0; i < 48; ++i) {
        obstacles[i].active = 0;
    }
    savedObstacles = new ObstacleInstance[48];
}

void RPBowChallengeDataManager::saveObstacles() {
    for (int i = 0; i < 48; ++i) {
        savedObstacles[i] = obstacles[i];
    }
}

void RPBowChallengeDataManager::restoreObstacles() {
    for (int i = 0; i < 48; ++i) {
        obstacles[i] = savedObstacles[i];
    }
}

u32 RPBowChallengeDataManager::getDataSize() {
    return sizeof(ObstacleDataHeader) + sizeof(ObstacleSet) * header->setCount;
}

/**
 * @brief Resets pin hit states based on obstacle data and mapping
 *
 * @param pPinBitfield[out] Array of pin bitfields to update
 * @param pMgr Obstacle manager instance
 * @param obstacleSetIdx Index of the active obstacle set
 * @param useDirectMapping Flag to bypass the mapping array and use direct indexing
 */
void UpdatePinHitState(PinStatus* pPinStatus, RPBowChallengeDataManager* pMgr, u32 obstacleSetIdx, u32 useDirectMapping) {
    pPinStatus->pinBits[3] = 0;
    pPinStatus->pinBits[2] = 0;
    pPinStatus->pinBits[1] = 0;
    pPinStatus->pinBits[0] = 0;
    pPinStatus->pinCount = 10;

    const u32 pinMapping[10] = {0, 2, 1, 5, 4, 3, 9, 8, 7, 6};

    for (int i = 0; i < 10; i++) {
        u32 targetPin = useDirectMapping ? i : pinMapping[i];
        if (pMgr->dataPtr[obstacleSetIdx].pins[targetPin].hitTimer >= -1000.0f) {
            if (pMgr->dataPtr[obstacleSetIdx].pins[targetPin].unk_04 >= -1000.0f) {
                pPinStatus->pinBits[i / 30] |= (1 << (i % 30));
            }
        }
    }
}

/**
 * @brief Tests whether the ball has collided with any active obstacle
 *
 * @param obstacleSetIdx Index of the active obstacle set
 * @param pBall Position vector of the ball
 * @return 1 if a collision occurred, 0 otherwise
 */
u32 RPBowChallengeDataManager::checkObstacleCollision(u32 obstacleSetIdx, nw4r::math::VEC3* pBall) {
    for (int i = 0; i < 16; i++) {
        if (dataPtr[obstacleSetIdx].obstacles[i].scale > 0.000001f) {
            float threshold = dataPtr[obstacleSetIdx].obstacles[i].offsetZ;
            if (-pBall->z > threshold - 13.0f && -pBall->z < threshold + 4.0f) {
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Tests whether the ball has passed all obstacles in the current lane
 *
 * @param obstacleSetIdx Index of the active obstacle set
 * @param pBall Position vector of the ball
 * @return 1 if all active obstacles have been passed, 0 otherwise
 */
u32 RPBowChallengeDataManager::checkObstaclePassed(u32 obstacleSetIdx, nw4r::math::VEC3* pBall) {
    for (int i = 0; i < 16; i++) {
        if (dataPtr[obstacleSetIdx].obstacles[i].scale > 0.000001f) {
            if (-dataPtr[obstacleSetIdx].obstacles[i].offsetZ < pBall->z) {
                return 0;
            }
        }
    }

    return 1;
}

/**
 * @brief Initializes obstacle positions and states for a lane
 *
 * @param obstacleSetIdx Index of the active obstacle set
 * @param isRightSide Flag indicating if the lane is on the right side
 * @param spawnZ Z-coordinate to spawn the obstacles
 */
void RPBowChallengeDataManager::resetLaneObstacles(u32 obstacleSetIdx, u32 isRightSide, f32 spawnZ) {
    for (int i = 0; i < 48; i++) {
        obstacles[i].active = 0;
    }

    for (int i = 0; i < 16; i++) {
        ObstacleDef* pObstacleDef = &dataPtr[obstacleSetIdx].obstacles[i];
        ObstacleInstance* pState = &obstacles[i];

        pState->active = 0;

        if (pObstacleDef->scale > 0.000001f) {
            pState->body.initialize(10.0f, 0.5f, 1.0f, 0.0f);
            f32 posZ = -pObstacleDef->offsetZ;
            f32 adj = (isRightSide != 0) ? (pObstacleDef->offsetX) : (-pObstacleDef->offsetX);

            pState->body.state.position = nw4r::math::VEC3(spawnZ + adj, 0.0f, posZ);
            pState->baseScale = pObstacleDef->scale;
            pState->active = 1;
        }
    }
}

/**
 * @brief Represents a single collision triangle
 */
struct CollisionTriangle {
    // total size: 0x24
    nw4r::math::_VEC3 vertex[3];  // offset 0x0, size 0x24
};

/**
 * @brief Represents the geometric hull for an obstacle
 */
struct CollisionHull {
    // total size: 0x1B0
    CollisionTriangle triangles[12];  // offset 0x0, size 0x1B0
};

/**
 * @brief Updates collision geometry for all active obstacles
 */
void RPBowChallengeDataManager::updateObstacleCollisionBounds() {
    f32 scaleY = 2.329f;
    f32 scaleZ = 0.408f;

    for (int i = 0; i < 48; i++) {
        ObstacleInstance* pObstacle = &obstacles[i];

        if (pObstacle->active != 0) {
            nw4r::math::MTX34 mtx1(
                pObstacle->body.state.basisX.x, pObstacle->body.state.basisY.x, pObstacle->body.state.basisZ.x, pObstacle->body.state.position.x,
                pObstacle->body.state.basisX.y, pObstacle->body.state.basisY.y, pObstacle->body.state.basisZ.y, pObstacle->body.state.position.y,
                pObstacle->body.state.basisX.z, pObstacle->body.state.basisY.z, pObstacle->body.state.basisZ.z, pObstacle->body.state.position.z
            );

            const CollisionHull shapeData = {{
                { { { -1.0f, -1.0f,  1.0f }, {  1.0f, -1.0f,  1.0f }, {  1.0f,  1.0f,  1.0f } } },
                { { { -1.0f, -1.0f,  1.0f }, {  1.0f,  1.0f,  1.0f }, { -1.0f,  1.0f,  1.0f } } },
                { { { -1.0f,  1.0f,  1.0f }, {  1.0f,  1.0f,  1.0f }, {  1.0f,  1.0f, -1.0f } } },
                { { { -1.0f,  1.0f,  1.0f }, {  1.0f,  1.0f, -1.0f }, { -1.0f,  1.0f, -1.0f } } },
                { { { -1.0f,  1.0f, -1.0f }, {  1.0f,  1.0f, -1.0f }, {  1.0f, -1.0f, -1.0f } } },
                { { { -1.0f,  1.0f, -1.0f }, {  1.0f, -1.0f, -1.0f }, { -1.0f, -1.0f, -1.0f } } },
                { { { -1.0f, -1.0f, -1.0f }, {  1.0f, -1.0f, -1.0f }, {  1.0f, -1.0f,  1.0f } } },
                { { { -1.0f, -1.0f, -1.0f }, {  1.0f, -1.0f,  1.0f }, { -1.0f, -1.0f,  1.0f } } },
                { { {  1.0f, -1.0f,  1.0f }, {  1.0f, -1.0f, -1.0f }, {  1.0f,  1.0f, -1.0f } } },
                { { {  1.0f, -1.0f,  1.0f }, {  1.0f,  1.0f, -1.0f }, {  1.0f,  1.0f,  1.0f } } },
                { { { -1.0f, -1.0f, -1.0f }, { -1.0f, -1.0f,  1.0f }, { -1.0f,  1.0f,  1.0f } } },
                { { { -1.0f, -1.0f, -1.0f }, { -1.0f,  1.0f,  1.0f }, { -1.0f,  1.0f, -1.0f } } }
            }};

            for (int j = 0; j < 12; j++) {
                CollisionTriangleState* pPart = &pObstacle->triangles[j];
                f32 scaleX = pObstacle->baseScale;

                pPart->vertices[0] = nw4r::math::VEC3(
                    scaleX * shapeData.triangles[j].vertex[0].x,
                    scaleY * shapeData.triangles[j].vertex[0].y,
                    scaleZ * shapeData.triangles[j].vertex[0].z
                );

                pPart->vertices[1] = nw4r::math::VEC3(
                    scaleX * shapeData.triangles[j].vertex[1].x,
                    scaleY * shapeData.triangles[j].vertex[1].y,
                    scaleZ * shapeData.triangles[j].vertex[1].z
                );

                pPart->vertices[2] = nw4r::math::VEC3(
                    scaleX * shapeData.triangles[j].vertex[2].x,
                    scaleY * shapeData.triangles[j].vertex[2].y,
                    scaleZ * shapeData.triangles[j].vertex[2].z
                );

                // Transforms each vertex by the body matrix (in-place)
                nw4r::math::VEC3Transform(&pPart->vertices[0], &mtx1, &pPart->vertices[0]);
                nw4r::math::VEC3Transform(&pPart->vertices[1], &mtx1, &pPart->vertices[1]);
                nw4r::math::VEC3Transform(&pPart->vertices[2], &mtx1, &pPart->vertices[2]);

                // Computes all four differences before any cross product
                nw4r::math::VEC3 diff10 = pPart->vertices[1] - pPart->vertices[0];
                nw4r::math::VEC3 diff20 = pPart->vertices[2] - pPart->vertices[0];
                nw4r::math::VEC3 diff21 = pPart->vertices[2] - pPart->vertices[1];
                nw4r::math::VEC3 diff02 = pPart->vertices[0] - pPart->vertices[2];

                // Primary surface normal
                nw4r::math::VEC3Cross(&pPart->cross0, &diff10, &diff20);
                nw4r::math::VEC3Normalize(&pPart->cross0, &pPart->cross0);

                // Edge normals
                nw4r::math::VEC3Cross(&pPart->edgeNormals[0], &diff10, &pPart->cross0);
                nw4r::math::VEC3Cross(&pPart->edgeNormals[1], &diff21, &pPart->cross0);
                nw4r::math::VEC3Cross(&pPart->edgeNormals[2], &diff02, &pPart->cross0);

                nw4r::math::VEC3Normalize(&pPart->edgeNormals[0], &pPart->edgeNormals[0]);
                nw4r::math::VEC3Normalize(&pPart->edgeNormals[1], &pPart->edgeNormals[1]);
                nw4r::math::VEC3Normalize(&pPart->edgeNormals[2], &pPart->edgeNormals[2]);

                // Compute plane/edge bias
                nw4r::math::VEC3 diff01 = pPart->vertices[0] - pPart->vertices[1];
                pPart->edgeBias = -nw4r::math::VEC3Dot(&diff01, &pPart->edgeNormals[1]);
            }
        }
    }
}

void RPBowChallengeDataManager::fn_80340304() {}
