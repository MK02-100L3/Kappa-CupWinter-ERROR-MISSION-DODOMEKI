#include "stdafx.h"
#include "Sight.h"
#include "Player.h"
#include "GM1.h"
#include "GM2.h"
namespace
{
    Vector3 SIGHT_POSITION = Vector3(0.0f, 30.0f, 0.0f);
}
bool Sight::Start()
{
    position = SIGHT_POSITION;

    Sught.Init("Assets/Sprite/sight.dds", 200.0f, 200.0f);
    Sught.SetPosition(position);
    Sught.SetScale(Vector3(1.0f, 1.0f, 0.0f));
    Sught.Update();

    return true;
}

void Sight::Update()
{
    if (!GM1::isPlaying && !GM2::isPlaying)
    {
        return;
    }
    Move();

    position.z = 0.0f;

    Sught.SetPosition(position);
    Sught.Update();
}
void Sight::Move()
{
    moveSpeed.x = 0.0f;
    moveSpeed.y = 0.0f;

    float stickY = g_pad[0]->GetRStickYF();
    float stickX = g_pad[0]->GetRStickXF();

    float speed = 40.0f;
    float maxDistance = 550.0f;

    moveSpeed.x = stickX * speed;
    moveSpeed.y = stickY * speed;

    // 移動量を座標に反映
    position.x += moveSpeed.x;
    position.y += moveSpeed.y;


    // 画面中央からの距離を計算
    float distance = sqrtf(position.x * position.x + position.y * position.y);

    // 最大距離を超えた場合
    if (distance > maxDistance)
    {
        float scale = maxDistance / distance;

        position.x *= scale;
        position.y *= scale;
    }
}
void Sight::Render(RenderContext& rc)
{

    Sught.Draw(rc);
}