#include "stdafx.h"
#include "Cube.h"
#include "Player.h"
#include "WhiteCell.h"
#include "HelT.h"
#include "PlayerBullet.h"
#include "ColliderGM.h"
#include "GM1.h"
#include "GM2.h"
Cube::Cube()
{
	position = Vector3(0.0f, 0.0f, 100.0f);
	modelRender.Init("Assets/modelData/Stage/Cube.tkm");
	C = rand() % 6 + 1;
	//C = 1;
	isHitPlayer = false;
	modelRender.SetPosition(position);
	modelRender.Update();
}
Cube::~Cube()
{

}
bool Cube::Start()
{
	// ▼BoxColliderの生成
	boxCollider.Create(Vector3(400.0f, 400.0f, 400.0f));

	// ▼回転の初期設定
	cubeRot.SetRotationDegY(0.0f);

	// ▼RigidBodyの設定
	RigidBodyInitData rbInfo{};

	rbInfo.pos = position;
	rbInfo.rot = cubeRot;
	rbInfo.collider = &boxCollider;
	rbInfo.mass = 0.0f;
	rbInfo.restitution = 0.0f;

	rigidBody.Init(rbInfo);
	rigidBody.GetBody()->setUserIndex(ID_Cube);
	// ▼Kinematic化
	btRigidBody* body = rigidBody.GetBody();

	int flags = body->getCollisionFlags();

	flags &= ~btCollisionObject::CF_STATIC_OBJECT;
	flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

	body->setCollisionFlags(flags);

	// ▼スリープ無効化
	body->setActivationState(DISABLE_DEACTIVATION);
	return true;
}
void Cube::Update()
{
	if (!GM1::isPlaying && !GM2::isPlaying)
	{
		return;
	}
	Vector3 oldPosition = position;
	if (player == nullptr)
	{
		player = FindGO<Player>("player");
	}
	if (whiteCell == nullptr)
	{
		whiteCell = FindGO<WhiteCell>("whiteCell");
	}


	Move();
	SyncCollider();
	//isHitPlayer = false;
	//isHitWhiteCell =false;
	//isHithelT = false;
	//if (helT != nullptr)
	//{
	//	Vector3 diff = position - helT->position;

	//	if (diff.Length() <= 200.0f)
	//	{
	//		isHithelT = true;
	//	}
	//}
	// 
	//▲コライダーの衝突判定で条件式を後で書き換える。

	// 接触中だけPlayerを押す
	if (isHitPlayer)
	{
		PlayerPush();
	}
	if (isHitWhiteCell)
	{
		WhiteCellPusu();
	}
	if (isHithelT)
	{
		HelTPush();
	}
	modelRender.SetPosition(position);
	modelRender.Update();
}
void Cube::Move()
{
	//▼移動距離
	float Move = 400.0f;
	float moveSpeed = 100.0f;
	if (moved >= Move)
	{
		//移動済み量>=移動距離ならば。

		moved = 0.0f;
		C = rand() % 6 + 1;
		//▲移動方向の抽選
		//C = 1;
	}
	float step =moveSpeed * g_gameTime->GetFrameDeltaTime();
	//▲f/fps 一秒間の移動数？
	float CanRan = Move - moved;
	//▲移動可能距離
	if (step > CanRan)
	{
		step=CanRan;
	}
	if (step <= 0.0f)
	{
		displacement = Vector3(0.0f, 0.0f, 0.0f);
		return;
	}
	
      displacement = Vector3(0.0f, 0.0f, 0.0f);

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

	case 5: // +Z
		displacement.z = step;
		break;

	case 6: // -Z
		displacement.z = -step;
		break;
	}
	Vector3 oldPosition = position;

	position += displacement;

	HeightLimit();

	// 実際に移動した距離
	displacement = position - oldPosition;

	moved += step;

	modelRender.SetPosition(position);
	modelRender.Update();
	
}
void Cube::HeightLimit()
{
    if (!isHeightLimit)
    {
        return;
    }

    if (position.y >= 250.0f)
    {
        position.y = 250.0f;
    }

    if (position.y <= -250.0f)
    {
        position.y = -250.0f;
    }
}
void Cube::SyncCollider()
{
	rigidBody.SetPositionAndRotation(
		position,
		cubeRot
	);

	btRigidBody* body = rigidBody.GetBody();

	if (body->getMotionState() != nullptr)
	{
		body->getMotionState()->setWorldTransform(
			body->getWorldTransform()
		);
	}

	PhysicsWorld::GetInstance()
		->GetDynamicWorld()
		->updateSingleAabb(body);
}
void Cube::HelTPush()
{
	if (helT == nullptr || helT->HP <= 0.0f)
	{
		return;
	}
	helT->position += displacement;

	// ▼HelTのColliderを同期
	helT->SyncCollider();

	// ▼HelTのモデルを同期
	helT->modelRender.SetPosition(helT->position);
	helT->modelRender.Update();
}
void Cube::PlayerPush()
{
	// ▼急加速中は押し出さない
	if (player == nullptr ||
		player->isAcceleration)
	{
		return;
	}

	player->position += displacement;
	player->HeightLimit();

	player->SyncCollider();

	player->modelRender.SetPosition(player->position);
	player->modelRender.Update();
}
void Cube::WhiteCellPusu()
{
	if (whiteCell == nullptr)
	{
		return;
	}

	whiteCell->position += displacement;

	// ▼白血球型のColliderを同期
	whiteCell->SyncCollider();

	// ▼白血球型のモデルを同期
	whiteCell->modelRender.SetPosition(
		whiteCell->position
	);

	whiteCell->modelRender.Update();
}

void Cube::Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}