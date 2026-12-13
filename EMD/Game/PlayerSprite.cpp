#include "stdafx.h"
#include "PlayerSprite.h"
#include <cmath>
#include <cstdlib>

bool PlayerSprite::Start()
{
    model.Init("Assets/Sprite/Player/Player1.dds", 512, 512);
    model.SetScale(Vector3(0.3f, 0.3f, 1.0f));

    ChangeAction();

    model.SetPosition(PlayerPos);
    model.Update();

    return true;
}
void PlayerSprite::Update()
{
    float dt = g_gameTime->GetFrameDeltaTime();

    ActionTimer += dt;

    // 行動時間が終わったら次の行動へ
    if (ActionTimer >= ActionDuration)
    {
        ChangeAction();
    }

    Move();
    DepthMove();
    model.SetPosition(PlayerPos);
    model.Update();
}

void PlayerSprite::ChangeAction()
{
    ActionTimer = 0.0f;

    // 1～4の行動をランダム抽選
    Pc = rand() % 4 + 1;

    // 行動時間もランダム
    ActionDuration = static_cast<float>(rand() % 6 + 2);
    // 2～5秒

    PlayerAngle = 0.0f;

    switch (Pc)
    {
    case 1: // 左 → 右
        PlayerPos = Vector3(-LimitX, static_cast<float>(rand() % 401 - 200), 0.0f);
        PlayerSpeed = static_cast<float>(rand() % 200 + 150); // 150～349
        break;

    case 2: // 右 → 左
        PlayerPos = Vector3(LimitX, static_cast<float>(rand() % 401 - 200), 0.0f);
        PlayerSpeed = static_cast<float>(rand() % 200 + 150);
        break;

    case 3: // 八の字
        PlayerPos = Vector3(0.0f, 0.0f, 0.0f);
        PlayerSpeed = 1.5f;   // 角度の進み速度として使う
        break;

    case 4: // 楕円飛行
        PlayerPos = Vector3(0.0f, 0.0f, 0.0f);
        PlayerSpeed = 1.2f;
        break;
    }
}
// 飛行軌道
void PlayerSprite::Move()
{
    float dt = g_gameTime->GetFrameDeltaTime();

    switch (Pc)
    {
    case 1: // 左 → 右
        PlayerPos.x += PlayerSpeed * dt;

        if (PlayerPos.x > LimitX)
        {
            ChangeAction();
        }
        break;

    case 2: // 右 → 左
        PlayerPos.x -= PlayerSpeed * dt;

        if (PlayerPos.x < -LimitX)
        {
            ChangeAction();
        }
        break;

    case 3: // 八の字
        PlayerAngle += PlayerSpeed * dt;

        PlayerPos.x = 900.0f * sinf(PlayerAngle);
        PlayerPos.y = 500.0f * sinf(PlayerAngle * 2.0f);
        break;

    case 4: // 楕円飛行
        PlayerAngle += PlayerSpeed * dt;

        PlayerPos.x = 900.0f * cosf(PlayerAngle);
        PlayerPos.y = 500.0f * sinf(PlayerAngle);
        break;
    }
}
// 画面外判定
//bool PlayerSprite::IsPlayerOutside()
//{
//    return fabsf(PlayerPos.x) > LimitX
//        || fabsf(PlayerPos.y) > LimitY;
//}
void PlayerSprite::DepthMove()
{
    float dt = g_gameTime->GetFrameDeltaTime();

    DepthAngle += DepthSpeed * dt;

    // 0.0～1.0の間を往復
    Depth = (sinf(DepthAngle) + 1.0f) * 0.5f;

    // 奥行きに応じて拡縮
    float scale = MinScale
        + (MaxScale - MinScale) * Depth;

    model.SetScale(Vector3(scale, scale, 1.0f));
}

void PlayerSprite::Render(RenderContext& rc)
{
    // Title側で描画順を管理するため空にする
}

void PlayerSprite::DrawSprite(RenderContext& rc)
{
    model.Draw(rc);
}