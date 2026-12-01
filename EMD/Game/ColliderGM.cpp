#include "stdafx.h"
#include "ColliderGM.h"
#include "Player.h"
#include "Cube.h"
#include "WhiteCell.h"
#include "HelT.h"
#include "EnemyBullet.h"
#include "PlayerBullet.h"
#include "WhiteCell.h"
#include "Target.h"

void ColliderGM::PlayerCube(
    Player* player, Cube* cube)
{
    if (player == nullptr || cube == nullptr)
    {
        return;
    }

    if (player->rigidBody.GetBody() == nullptr ||
        cube->rigidBody.GetBody() == nullptr)
    {
        return;
    }

    bool hitCube = false;

    PhysicsWorld::GetInstance()->ContactTest(
        player->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Cube)
            {
                if (&other == cube->rigidBody.GetBody())
                {
                    hitCube = true;
                }
            }
        }
    );

    // ▼今回抜けていた処理！
    cube->isHitPlayer = hitCube;
}
bool ColliderGM::CheckPlayerCube(Player* player)
{
    if (player == nullptr)
    {
        return false;
    }

    if (player->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        player->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Cube)
            {
                hit = true;
            }
        }
    );

    return hit;
}
void ColliderGM::CubeWhiteCell(
    Cube* cube, WhiteCell* whiteCell)
{
    if (cube == nullptr || whiteCell == nullptr)
    {
        return;
    }

    if (cube->rigidBody.GetBody() == nullptr ||
        whiteCell->rigidBody.GetBody() == nullptr)
    {
        return;
    }

    bool hitWhiteCell = false;

    PhysicsWorld::GetInstance()->ContactTest(
        cube->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_WhiteCell)
            {
                if (&other == whiteCell->rigidBody.GetBody())
                {
                    hitWhiteCell = true;
                }
            }
        }
    );

    // ▼判定結果を渡す
    cube->isHitWhiteCell = hitWhiteCell;
}
bool ColliderGM::CheckWhiteCellCube(
    WhiteCell* whiteCell)
{
    if (whiteCell == nullptr)
    {
        return false;
    }

    if (whiteCell->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        whiteCell->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Cube)
            {
                hit = true;
            }
        }
    );

    return hit;
}
bool ColliderGM::CheckWhiteCellPlayer(WhiteCell* whiteCell)
{
    if (whiteCell == nullptr)
    {
        return false;
    }

    if (whiteCell->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        whiteCell->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Player)
            {
                hit = true;
            }
        }
    );

    return hit;
}
void ColliderGM::CubeHelT(Cube* cube, HelT* helT)
{
    if (cube == nullptr || helT == nullptr)
    {
        return;
    }

    if (cube->rigidBody.GetBody() == nullptr ||
        helT->rigidBody.GetBody() == nullptr)
    {
        return;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        cube->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_HelT)
            {
                if (&other == helT->rigidBody.GetBody())
                {
                    hit = true;
                }
            }
        }
    );

    cube->isHithelT = hit;
}
bool ColliderGM::CheckHelTCube(HelT* helT)
{
    if (helT == nullptr)
    {
        return false;
    }

    if (helT->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        helT->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Cube)
            {
                hit = true;
            }
        }
    );

    return hit;
}
bool ColliderGM::CheckEnemyBulletPlayer(EnemyBullet* bullet)
{
    if (bullet == nullptr)
    {
        return false;
    }

    if (bullet->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        bullet->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Player)
            {
                hit = true;
            }
        }
    );

    return hit;
}
WhiteCell* ColliderGM::CheckPlayerBulletWhiteCell(
    PlayerBullet* bullet)
{
    if (bullet == nullptr)
    {
        return nullptr;
    }

    if (bullet->rigidBody.GetBody() == nullptr)
    {
        return nullptr;
    }

    WhiteCell* hitCell = nullptr;

    PhysicsWorld::GetInstance()->ContactTest(
        bullet->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (hitCell != nullptr)
            {
                return;
            }

            if (other.getUserIndex() == ID_WhiteCell)
            {
                WhiteCell* cell =
                    static_cast<WhiteCell*>(
                        other.getUserPointer()
                        );

                if (cell != nullptr && cell->HP > 0.0f)
                {
                    hitCell = cell;
                }
            }
        }
    );

    return hitCell;
}
HelT* ColliderGM::CheckPlayerBulletHelT(
    PlayerBullet* bullet)
{
    if (bullet == nullptr)
    {
        return nullptr;
    }

    if (bullet->rigidBody.GetBody() == nullptr)
    {
        return nullptr;
    }

    HelT* hitHelT = nullptr;

    PhysicsWorld::GetInstance()->ContactTest(
        bullet->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (hitHelT != nullptr)
            {
                return;
            }

            if (other.getUserIndex() == ID_HelT)
            {
                HelT* helT =
                    static_cast<HelT*>(
                        other.getUserPointer()
                        );

                if (helT != nullptr && helT->HP > 0.0f)
                {
                    hitHelT = helT;
                }
            }
        }
    );

    return hitHelT;
}
bool ColliderGM::CheckPlayerStage(Player* player)
{
    if (player == nullptr)
    {
        return false;
    }

    if (player->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        player->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Stage)
            {
                hit = true;
            }
        }
    );

    return hit;
}
bool ColliderGM::CheckCubeStage(Cube* cube)
{
    if (cube == nullptr)
    {
        return false;
    }

    if (cube->rigidBody.GetBody() == nullptr)
    {
        return false;
    }

    bool hit = false;

    PhysicsWorld::GetInstance()->ContactTest(
        cube->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (other.getUserIndex() == ID_Stage)
            {
                hit = true;
            }
        }
    );

    return hit;
}
Target* ColliderGM::CheckPlayerBulletTarget(
    PlayerBullet* bullet)
{
    if (bullet == nullptr)
    {
        return nullptr;
    }

    if (bullet->rigidBody.GetBody() == nullptr)
    {
        return nullptr;
    }

    Target* hitTarget = nullptr;

    PhysicsWorld::GetInstance()->ContactTest(bullet->rigidBody,

        [&](const btCollisionObject& other)
        {
            if (hitTarget != nullptr)
            {
                return;
            }

            if (other.getUserIndex() == ID_Target)
            {
                Target* target =
                    static_cast<Target*>(other.getUserPointer());

                if (target != nullptr &&
                    target->HP > 0.0f)
                {
                    hitTarget = target;
                }
            }
        }
    );

    return hitTarget;
}