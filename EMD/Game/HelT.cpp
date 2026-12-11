#include "stdafx.h"
#include "HelT.h"
#include "Player.h"
#include"EnemyBullet.h"
#include "ColliderGM.h"
#include "GM1.h"
HelT::HelT()
{
	modelRender.Init("Assets/modelData/Hel/Hel_Fixed_Front180.tkm");
	
	position = Vector3(0.0f,0.0f,1000.0f);
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	C = rand() % 6 + 1;
	//C = 2;
	modelRender.SetPosition(position);
	modelRender.Update();
}
HelT::~HelT()
{
}
bool HelT::Start()
{
	player = FindGO<Player>("player");
	// ▼BoxCollider生成
	boxCollider.Create(
		Vector3(200.0f, 100.0f, 200.0f)
	);

	// ▼初期回転
	helTRot.SetRotationDegY(0.0f);

	// ▼RigidBody設定
	RigidBodyInitData rbInfo{};

	rbInfo.pos = position;
	rbInfo.rot = helTRot;
	rbInfo.collider = &boxCollider;
	rbInfo.mass = 0.0f;
	rbInfo.restitution = 0.0f;

	rigidBody.Init(rbInfo);

	// ▼ID登録
	btRigidBody* body = rigidBody.GetBody();
	body->setUserIndex(ID_HelT);

	// ▼追加
	body->setUserPointer(this);

	// ▼Kinematic化
	int flags = body->getCollisionFlags();

	flags &= ~btCollisionObject::CF_STATIC_OBJECT;
	flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

	body->setCollisionFlags(flags);

	// ▼スリープ無効化
	body->setActivationState(DISABLE_DEACTIVATION);
	return true;
}
void HelT::SyncCollider()
{
	rigidBody.SetPositionAndRotation(
		position,
		helTRot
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
void HelT::Update()
{
	if (!GM1::isPlaying)
	{
		return;
	}
	if (HP <= 0.0f)
	{
		return;
	}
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
		if (isMove)
		{
			Move();

			AttackControl();
		}
	}
	SyncCollider();
	modelRender.SetPosition(position);
	modelRender.Update();
}
void HelT::Idle()
{
	float Move = rand() % 400 + 100;
	float moveSpeed = rand() % 400 + 10;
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
void HelT::Move()
{
	if (player == nullptr)
	{
		return;
	}

	Vector3 diff = player->position - position;
	float distance = diff.Length();

	if (distance <= 0.001f)
	{
		return;
	}

	float minDistance = 200.0f;
	float maxDistance = 400.0f;

	float moveSpeed = 550.0f;
	float step = moveSpeed * g_gameTime->GetFrameDeltaTime();

	float moveAmount = 0.0f;

	if (distance < minDistance)
	{
		// 近すぎる → 逃走
		moveAmount = distance - minDistance;
	}
	else if (distance > maxDistance)
	{
		// 遠すぎる → 追跡
		moveAmount = distance - maxDistance;
	}

	// 1フレームの移動量を制限
	if (moveAmount > step)
	{
		moveAmount = step;
	}
	if (moveAmount < -step)
	{
		moveAmount = -step;
	}

	diff.Scale(moveAmount / distance);
	position += diff;
}
void HelT::Attack()
{
	if (player == nullptr)
	{
		return;
	}

	// ▼弾の生成位置
	Vector3 bulletPos = position;
	bulletPos.y -= 30.0f;

	// ▼発射した瞬間のPlayer座標
	Vector3 targetPos = player->position;

	// ▼弾の進行方向
	Vector3 direction = targetPos - bulletPos;

	// ▼方向ベクトルの長さ
	float distance = direction.Length();

	// ▼正規化
	if (distance > 0.001f)
	{
		direction.Scale(1.0f / distance);
	}
	else
	{
		// 座標が重なった場合の仮方向
		direction = Vector3(0.0f, 0.0f, -1.0f);
	}

	// ▼弾の生成
	EnemyBullet* bullet = NewGO<EnemyBullet>(0);

	// ▼初期座標と進行方向を渡す
	bullet->Initialize(bulletPos, direction);
}
void HelT::AttackControl()
{
	float deltaTime =
		g_gameTime->GetFrameDeltaTime();

	// ▼リロード中
	if (isReload)
	{
		reloadTimer += deltaTime;

		if (reloadTimer >= reloadInterval)
		{
			ammo = MAX_AMMO;

			reloadTimer = 0.0f;
			attackTimer = 0.0f;

			isReload = false;
		}

		return;
	}

	// ▼射撃間隔の計測
	attackTimer += deltaTime;

	if (attackTimer >= attackInterval)
	{
		attackTimer = 0.0f;

		// 撃つ・撃たないの抽選
		int shotRoll = rand() % 2 + 1;

		if (shotRoll == 1)
		{
			Attack();

			ammo--;

			// 弾切れ
			if (ammo <= 0)
			{
				isReload = true;
				reloadTimer = 0.0f;
			}
		}
	}
}
void HelT::Render(RenderContext& rc)
{
	if (HP <= 0.0f)
	{
		return;
	}

	modelRender.Draw(rc);
}