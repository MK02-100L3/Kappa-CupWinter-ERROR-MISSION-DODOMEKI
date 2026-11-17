#include "stdafx.h"
#include "WhiteCell.h"
#include "Player.h"
#include "ColliderGM.h"
WhiteCell::WhiteCell()
{
	modelRender.Init("Assets/modelData/Enemy1/Enemy1.tkm");
	C = rand() % 6+ 1;
	//C = 2;
	position = Vector3(0.0f, 0.0f, 1000.0f);
	modelRender.SetPosition(position);
	modelRender.Update();
}
WhiteCell::~WhiteCell()
{

}
bool WhiteCell::Start()
{
	// ▼BoxCollider生成
	boxCollider.Create(Vector3(190.0f, 70.0f, 190.0f));

	// ▼初期回転
	cellRot.SetRotationDegY(0.0f);

	// ▼RigidBody設定
	RigidBodyInitData rbInfo{};

	rbInfo.pos = position;
	rbInfo.rot = cellRot;
	rbInfo.collider = &boxCollider;
	rbInfo.mass = 0.0f;
	rbInfo.restitution = 0.0f;

	rigidBody.Init(rbInfo);

	// ▼ID登録
	btRigidBody* body = rigidBody.GetBody();

	body->setUserIndex(ID_WhiteCell);
	body->setUserPointer(this);
	// ▼Kinematic化
	int flags = body->getCollisionFlags();

	flags &= ~btCollisionObject::CF_STATIC_OBJECT;
	flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

	body->setCollisionFlags(flags);

	// ▼スリープ無効化
	body->setActivationState(DISABLE_DEACTIVATION);
	player = FindGO<Player>("player");
	return true;
}
void WhiteCell::Update()
{
	if (HP <= 0.0f)
	{
		return;
	}
	Vector3 oldPosition = position;
	Time += g_gameTime->GetFrameDeltaTime();
	if (!isMove)
	{
		Idle();
	}
	if (player != nullptr)
	{
		Vector3 diff = position - player->position;

		if (diff.Length() <= 400.0f)
		{
			isMove = true;
		}
	/*	if (diff.Length() <= 120.0f)
		{
			if (Time >= 1.0)
			{
				player->HP -= 10.0f;
				Time = 0.0f;
			}

		}
		else
		{
			Time = 0.0f;
		}*/


		if (isMove)
		{
			Attack();
		}
	}
	SyncCollider();

	// ▼Cubeへのすり抜け防止
	bool hitCube = ColliderGM::CheckWhiteCellCube(this);
	bool hitPlayer = ColliderGM::CheckWhiteCellPlayer(this);

	if (hitCube || hitPlayer)
	{
		position = oldPosition;
	}
	// ▼Playerへのダメージ処理
	if (hitPlayer && player != nullptr)
	{
		if (Time >= 0.2f)
		{
			player->HP -= 10.0f;
			Time = 0.0f;
		}
	}
	else
	{
		Time = 0.0f;
	}
	SyncCollider();
	modelRender.SetPosition(position);
	modelRender.Update();
	

}
void WhiteCell::Idle()
{
	float Move = rand() % 400+100;
	//float moveSpeed = rand() % 400+10;
	float moveSpeed =100;

	if (moved >= Move)
	{
		//移動済み量>=移動距離ならば。

		moved = 0.0f;
		C = rand() % 6 + 1;
		//C = 2;
		//▲移動方向の抽選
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
		return;
	}

	displacement = Vector3(0.0f, 0.0f, 0.0f);

	// 立方体の頂点方向
	float diagonal = step / sqrtf(3.0f);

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

	Vector3 nextPosition = position + displacement;
	position = nextPosition;
	moved += step;

	modelRender.SetPosition(position);
	modelRender.Update();
}
void WhiteCell::Attack()
{
	if (player == nullptr)
	{
		return;
	}
	Vector3 diff = player->position - position;
	float distance = diff.Length();
	if (diff.Length() <= 0.5f)
	{
		return;
	}
	float moveSpeed = 200.0f;

	float step =	moveSpeed * g_gameTime->GetFrameDeltaTime();

	// Playerを通り過ぎないように制限
	if (step > distance)
	{
		step = distance;
	}

	// Player方向へ移動
	diff.Scale(step / distance);

	position += diff;

	modelRender.SetPosition(position);
	modelRender.Update();

}
void WhiteCell::SyncCollider()
{
	rigidBody.SetPositionAndRotation(
		position,
		cellRot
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
void WhiteCell::Render(RenderContext& rc)
{
	if (HP <= 0.0f)
	{
		return;
	}

	modelRender.Draw(rc);
}
