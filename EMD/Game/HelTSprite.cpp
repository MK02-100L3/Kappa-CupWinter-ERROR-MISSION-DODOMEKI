#include "stdafx.h"
#include "HelTSprite.h"
#include "PlayerSprite.h"
HelTSprite::HelTSprite()
{

}
HelTSprite::~HelTSprite()
{

}
bool HelTSprite::Start()
{
    model.Init("Assets/Sprite/helT/hel1.dds", 512, 512);
    model.SetScale(Vector3(0.3f, 0.3f, 1.0f));
    EnemyPos = Vector3(500.0f, 200.0f, 0.0f);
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
void HelTSprite::Update()
{
    if (player != nullptr)
    {
        Vector3 diff = player->GetPosition() - EnemyPos;

        if (diff.Length() <= SearchDistance)
        {
            isMove = true;
        }
    }

    if (isMove)
    {
        Move();
    }
    else
    {
        Idle();
    }
    DepthMove(); 
    model.SetPosition(EnemyPos);
    model.Update();
}
void HelTSprite::Idle()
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
    EnemyPos += displacement;
    moved += step;
}
void HelTSprite::Move()
{
    if (player == nullptr)
    {
        return;
    }

    Vector3 diff = player->GetPosition() - EnemyPos;
    diff.z = 0.0f;

    float distance = diff.Length();

    float dt = g_gameTime->GetFrameDeltaTime();
    float step = FollowSpeed * dt;

    if (distance <= 0.001f)
    {
        // 完全に重なった場合は画面中央側へ逃走
        EnemyPos.x += EnemyPos.x > 0.0f ? -step : step;
    }
    else
    {
        // 維持距離との差
        float gap = distance - KeepDistance;

        if (gap > 0.0f)
        {
            // ▼遠すぎる場合は接近
            if (step > gap)
            {
                step = gap;
            }

            diff.Scale(step / distance);
            EnemyPos += diff;
        }
        else if (gap < 0.0f)
        {
            // ▼近すぎる場合は逃走
            if (step > -gap)
            {
                step = -gap;
            }

            diff.Scale(step / distance);
            EnemyPos -= diff;
        }
    }

    // ▼逃走時の画面外制限
    if (EnemyPos.x > LimitX)
        EnemyPos.x = LimitX;

    if (EnemyPos.x < -LimitX)
        EnemyPos.x = -LimitX;

    if (EnemyPos.y > LimitY)
        EnemyPos.y = LimitY;

    if (EnemyPos.y < -LimitY)
        EnemyPos.y = -LimitY;
}
void HelTSprite::DepthMove()
{
    float dt = g_gameTime->GetFrameDeltaTime();

    DepthAngle += DepthSpeed * dt;

    Depth = (sinf(DepthAngle) + 1.0f) * 0.5f;

    float scale =
        MinScale + (MaxScale - MinScale) * Depth;

    model.SetScale(Vector3(scale, scale, 1.0f));
}
void HelTSprite::Render(RenderContext& rc)
{}

void HelTSprite::DrawSprite(RenderContext& rc)
{
    model.Draw(rc);
}