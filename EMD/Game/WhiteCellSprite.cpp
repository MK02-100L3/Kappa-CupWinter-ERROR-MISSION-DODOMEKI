#include "stdafx.h"
#include "WhiteCellSprite.h"
#include "PlayerSprite.h"
#include <cmath>
#include <cstdlib>
WhiteCellSprite::WhiteCellSprite()
{

}
WhiteCellSprite::~WhiteCellSprite()
{

}
bool WhiteCellSprite::Start()
{
    model.Init("Assets/Sprite/WhiteCell/WhiteCell1.dds", 512, 512);
    model.SetScale(Vector3(0.3f, 0.3f, 1.0f));
    EnemyPos = Vector3(
        static_cast<float>(rand() % 1201 - 600),
        static_cast<float>(rand() % 601 - 300),
        0.0f
    );
    // 奥行きの初期位相をランダム抽選
    DepthAngle =
        static_cast<float>(rand() % 628) / 100.0f;

    // 奥行きの変化速度をランダム抽選
    DepthSpeed =
        static_cast<float>(rand() % 101 + 50) / 100.0f;
    model.SetPosition(EnemyPos);

    model.Update();

    return true;
}
void WhiteCellSprite::Update()
{
    // 索敵判定
    if (player != nullptr)
    {
        Vector3 diff = player->GetPosition() - EnemyPos;

        if (diff.Length() <= SearchDistance)
        {
            isMove = true;
        }
    }

    // 追尾・パトロールの切り替え
    if (isMove)
    {
        Move();
    }
    else
    {
        Idle();
    }
    DepthMove(); 

    // DDSへの座標反映
    model.SetPosition(EnemyPos);
    model.Update();
}
void WhiteCellSprite::Idle()
{
    if (moved >= MoveDistance)
    {
        moved = 0.0f;

        // 移動方向・距離・速度の抽選
        C = rand() % 4 + 1;
        MoveDistance = rand() % 400 + 100;
        moveSpeed = rand() % 400 + 10;
    }

    float step = moveSpeed * g_gameTime->GetFrameDeltaTime();

    float CanRan = MoveDistance - moved;

    if (step > CanRan)
    {
        step = CanRan;
    }

    if (step <= 0.0f)
    {
        return;
    }

    displacement = Vector3::Zero;

    switch (C)
    {
    case 1: // +Y
        displacement.y = step;
        break;

    case 2: // -Y
        displacement.y = -step;
        break;

    case 3: // -X
        displacement.x = -step;
        break;

    case 4: // +X
        displacement.x = step;
        break;
    }
    EnemyPos += displacement;
    moved += step;

    // ▼画面外への移動制限
    if (EnemyPos.x >= LimitX)
    {
        EnemyPos.x = LimitX;
        moved = MoveDistance;
    }
    else if (EnemyPos.x <= -LimitX)
    {
        EnemyPos.x = -LimitX;
        moved = MoveDistance;
    }

    if (EnemyPos.y >= LimitY)
    {
        EnemyPos.y = LimitY;
        moved = MoveDistance;
    }
    else if (EnemyPos.y <= -LimitY)
    {
        EnemyPos.y = -LimitY;
        moved = MoveDistance;
    }
 
}

void WhiteCellSprite::Move()
{
    if (player == nullptr)
    {
        return;
    }

    Vector3 target = player->GetPosition() + FollowOffset;
    Vector3 diff = target - EnemyPos;

    float distance = diff.Length();

    if (distance <= 0.5f)
    {
        return;
    }

    float step = FollowSpeed * g_gameTime->GetFrameDeltaTime();

    // Playerを通り過ぎないようにする
    if (step > distance)
    {
        step = distance;
    }

    diff.Scale(step / distance);

    EnemyPos += diff;
}
void WhiteCellSprite::DepthMove()
{
    float dt = g_gameTime->GetFrameDeltaTime();

    DepthAngle += DepthSpeed * dt;

    Depth = (sinf(DepthAngle) + 1.0f) * 0.5f;

    float scale =
        MinScale + (MaxScale - MinScale) * Depth;

    model.SetScale(Vector3(scale, scale, 1.0f));
}
void WhiteCellSprite::Render(RenderContext& rc)
{}

void WhiteCellSprite::DrawSprite(RenderContext& rc)
{
    model.Draw(rc);
}