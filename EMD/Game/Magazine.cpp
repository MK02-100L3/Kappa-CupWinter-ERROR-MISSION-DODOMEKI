#include "stdafx.h"
#include "Magazine.h"
#include "Player.h"
Magazine::Magazine()
{
	position = Vector3(0.0f, 0.0f, 0.0f);
	model.Init("Assets/modelData/Item/Bullet.tkm");
	model.SetPosition(position);
	model.Update();
}
Magazine::~Magazine()
{

}
bool Magazine::Start()
{
	return true;
}
void Magazine::Update()
{
    Player* player = FindGO<Player>("player");

    if (player != nullptr)
    {
        // ▼Playerとの距離計算
        Vector3 diff = position - player->position;

        // ▼取得判定
        if (diff.Length() <= pickupDistance)
        {
            player->AddMagazine();

            DeleteGO(this);
            return;
        }

        // ▼後方デスポーン判定（今回追加）
        if (diff.z < -deleteDistance)
        {
            DeleteGO(this);
            return;
        }
    }

    model.SetPosition(position);
    model.Update();
}
void Magazine::Render(RenderContext& rc)
{
	model.Draw(rc);
}