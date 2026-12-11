#include "stdafx.h"
#include "Stage.h"
#include "Player.h"
#include "ColliderGM.h"
Stage::Stage()
{
	position = Vector3(0.0f, 0.0f, 4000.0f);
	modelRender.Init("Assets/modelData/Stage/Stage1_Fixed.tkm");

	//Hands On 2 PhysicsStaticObjectの初期化。
	//physicsStaticObject.CreateFromModel(modelRender.GetModel(),modelRender.GetModel().GetWorldMatrix());
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	modelRender.SetPosition(position);
	modelRender.Update();
}
Stage::~Stage()
{
}
bool Stage::Start()
{
	player = FindGO<Player>("player");

	modelRender.SetPosition(position);
	modelRender.Update();

	// ▼物理コライダー生成
	physicsStaticObject.CreateFromModel(modelRender.GetModel(),modelRender.GetModel().GetWorldMatrix());

	oldPosition = position;
	// ▼Stageの識別IDを登録
	auto* body =physicsStaticObject.GetbtCollisionObject();

	if (body != nullptr)
	{
		body->setUserIndex(ID_Stage);
	}

	return true;
}
void Stage::Update()
{
	if (player == nullptr)
	{
		player = FindGO<Player>("player");
	}

	if (player == nullptr)
	{
		isDraw = false;
		return;
	}

	float diffZ = position.z - player->position.z;

	isDraw =
		diffZ <= frontDrawDistance &&
		diffZ >= -backDrawDistance;
	modelRender.SetPosition(position);
	modelRender.Update();

	// 座標が変化した場合だけ同期
	if (position.x != oldPosition.x ||
		position.y != oldPosition.y ||
		position.z != oldPosition.z)
	{
		SyncCollider();
	}
}
void Stage::SyncCollider()
{
	auto* body =
		physicsStaticObject.GetbtCollisionObject();

	if (body == nullptr)
	{
		return;
	}

	// 前回からの移動差分
	Vector3 diff = position - oldPosition;

	btTransform transform =
		body->getWorldTransform();

	transform.setOrigin(
		transform.getOrigin() +
		btVector3(diff.x, diff.y, diff.z)
	);

	body->setWorldTransform(transform);

	// 衝突判定領域を更新
	PhysicsWorld::GetInstance()
		->GetDynamicWorld()
		->updateSingleAabb(body);

	oldPosition = position;
}
void Stage::Render(RenderContext& rc)
{
	if (!isDraw)
	{
		return;
	}

	modelRender.Draw(rc);
}