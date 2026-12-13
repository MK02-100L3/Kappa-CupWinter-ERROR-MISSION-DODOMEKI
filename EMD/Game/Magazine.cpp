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
        position = player->position;
        position.z += 1000.0f;
    }

    model.SetPosition(position);
    model.Update();
}
void Magazine::Render(RenderContext& rc)
{
	model.Draw(rc);
}