#include "stdafx.h"
#include "Target.h"
#include "ColliderGM.h"
#include "PlayerBullet.h"
#include "Player.h"
#include "GM2.h"
Target::Target()
{
	position = Vector3(0.0f, 0.0f, 2000.0f);
	model.Init("Assets/modelData/Stage/taget.tkm");
	model.SetPosition(position);
	model.Update();
	C = rand() % 6 + 1;
}
Target::~Target()
{

}
bool Target::Start()
{
	modelRot.SetRotationDegX(-90.0f);

	model.SetPosition(position);
	model.SetRotation(modelRot);
	model.Update();

	// ▼コライダー生成（寸法は仮）
	boxCollider.Create(
		Vector3(270.0f, 60.0f, 270.0f));

	RigidBodyInitData rbInfo{};

	rbInfo.pos = position;
	rbInfo.rot = modelRot;
	rbInfo.collider = &boxCollider;
	rbInfo.mass = 0.0f;
	rbInfo.restitution = 0.0f;

	rigidBody.Init(rbInfo);

	btRigidBody* body = rigidBody.GetBody();

	body->setUserIndex(ID_Target);
	body->setUserPointer(this);

	// ▼Kinematic化
	int flags = body->getCollisionFlags();

	flags &= ~btCollisionObject::CF_STATIC_OBJECT;
	flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

	body->setCollisionFlags(flags);
	body->setActivationState(DISABLE_DEACTIVATION);

	return true;
}
void Target::Update()
{
	if (HP <= 0.0f)
	{
		if (gm2 != nullptr)
		{
			gm2->AddTargetScore();
		}

		DeleteGO(this);
		return;
	}
	// ▼Playerが通過した場合
	Player* player = FindGO<Player>("player");

	if (player != nullptr)
	{
		if (position.z < player->position.z - 500.0f)
		{
			DeleteGO(this);
			return;
		}
	}

	// ▼移動処理
	if (isMove)
	{
		Move();
	}

	SyncCollider();

	model.SetPosition(position);
	model.Update();
}
void Target::Move()
{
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
	float step = moveSpeed * g_gameTime->GetFrameDeltaTime();
	//▲f/fps 一秒間の移動数？
	float CanRan = Move - moved;
	//▲移動可能距離
	if (step > CanRan)
	{
		step = CanRan;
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

	// 実際に移動した距離
	displacement = position - oldPosition;

	moved += step;

}
void Target::SyncCollider()
{
	rigidBody.SetPositionAndRotation(
		position,
		modelRot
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
void Target::Render(RenderContext& rc)
{
	model.Draw(rc);
}