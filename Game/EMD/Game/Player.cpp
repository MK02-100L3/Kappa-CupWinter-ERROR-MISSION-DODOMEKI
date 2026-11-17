#include "stdafx.h"
#include "Player.h"
#include "PlayerBullet.h"
#include "Sight.h"
#include "PlayerCamera.h"
#include "ColliderGM.h"
Player::Player()
{
	position = Vector3(0.0f,0.0f,-1000.0f);
	modelRender.Init("Assets/modelData/Player/PlayerD.tkm");
	PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	modelRender.SetPosition(position);
	modelRender.Update();
}
Player::~Player()
{

}
bool Player::Start()
{
	// ▼BoxColliderの生成
	boxCollider.Create(Vector3(300.0f, 120.0f, 300.0f));

	// ▼初期回転
	modelRot.SetRotationDegY(0.0f);

	// ▼RigidBodyの初期設定
	RigidBodyInitData rbInfo{};

	rbInfo.pos = position;
	rbInfo.rot = modelRot;
	rbInfo.collider = &boxCollider;
	rbInfo.mass = 0.0f;
	rbInfo.restitution = 0.0f;

	rigidBody.Init(rbInfo);
	rigidBody.GetBody()->setUserIndex(ID_Player);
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
void Player::Update()
{
	Attack();

	// ▼移動・回転前の情報を保存
	Vector3 oldPosition = position;
	Quaternion oldRotation = modelRot;

	Move();
	Tilet();

	SyncCollider();

	// ▼移動後の接触判定
	if (ColliderGM::CheckPlayerCube(this))
	{
		// ▼移動・回転を取り消す
		position = oldPosition;
		modelRot = oldRotation;

		// ▼Colliderも元に戻す
		SyncCollider();
	}

	modelRender.SetPosition(position);
	modelRender.SetRotation(modelRot);
	modelRender.Update();
}

void Player::Attack()
{
	// 入力によってフラグだけ変更
	if (g_pad[0]->IsTrigger(enButtonLB1) || g_pad[0]->IsTrigger(enButtonRB1))
	{
		fireRequested = true;
	}

	// 発射要求がなければ何もしない
	if (!fireRequested)
	{
		return;
	}

	fireRequested = false;
	//Sight* sight = FindGO<Sight>("sight");
	// 10発撃ったら生成しない
	if (shotCount >= MAX_BULLETS)
	{
		return;
	}
	Sight* sight = FindGO<Sight>("sight");
	if (sight == nullptr)
	{
		return;
	}

	PlayerCamera* camera =
		FindGO<PlayerCamera>("camera");

	if (camera == nullptr)
	{
		return;
	}

	Vector3 bulletPos;

	float scale = 0.85f;

	// カメラの注視点を基準にする
	bulletPos.x = camera->target.x
		+ sight->position.x * scale;

	bulletPos.y = camera->target.y
		+ sight->position.y * scale;

	//bulletPos.y = camera->target.y + sight->position.y;
	//bulletPos.x = camera->target.x + sight->position.x;



	// Z座標だけPlayerを参照
	bulletPos.z = position.z;

	// 弾の生成
	PlayerBullet* bullet = NewGO<PlayerBullet>(0);

	bullet->Initialize(bulletPos);
	// 初期座標を渡す
	//bullet->Attack(bulletPos);
	// 発射数を加算
	shotCount++;
}
void Player::Move()
{
	float stickY = g_pad[0]->GetLStickYF();
	float stickX = g_pad[0]->GetLStickXF();

	// 移動速度（検証用）
	float speed = 400.0f;

	// 自動前進速度（今回は停止）
	float forwardSpeed = 300.0f;
	Vector3 moveSpeed;
	// XYZすべてに速度を設定
	moveSpeed.x = stickX * speed;
	moveSpeed.y = stickY * speed;
	moveSpeed.z = forwardSpeed;
	// ★移動速度を座標に反映
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	position.x += moveSpeed.x * deltaTime;
	position.y += moveSpeed.y * deltaTime;
	if (g_pad[0]->IsPress(enButtonB))
	{
		position.z += moveSpeed.z * deltaTime;

	}
	if (g_pad[0]->IsPress(enButtonX))
	{
		position.z -= moveSpeed.z * deltaTime;
	}
	modelRender.SetPosition(position);
	modelRender.Update();
}
void Player::Tilet()
{
	float stickY = g_pad[0]->GetLStickYF();
	float stickX = g_pad[0]->GetLStickXF();
	
	//▼上下
	Quaternion pitchRot;
	float maxPitch = 45.0f;
	float pitchDeg = -stickY * maxPitch;
	pitchRot.SetRotationDegX(pitchDeg);

	//▼左右
	Quaternion rollRot;
	float maxRoll = 80.0f;
	float rollDeg = -stickX * maxRoll;
	rollRot.SetRotationDegZ(rollDeg);

	//合成
	modelRot;
	modelRot = pitchRot * rollRot;
	modelRender.SetRotation(modelRot);
	modelRender.Update();
}
void Player::SyncCollider()
{
	// ▼RigidBodyに座標・回転を反映
	rigidBody.SetPositionAndRotation(
		position,
		modelRot
	);

	btRigidBody* body = rigidBody.GetBody();

	// ▼MotionStateも同期
	if (body->getMotionState() != nullptr)
	{
		body->getMotionState()->setWorldTransform(
			body->getWorldTransform()
		);
	}

	// ▼衝突判定領域の更新
	PhysicsWorld::GetInstance()
		->GetDynamicWorld()
		->updateSingleAabb(body);
}
void Player::Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}