#include "stdafx.h"
#include "Player.h"
#include "PlayerBullet.h"
#include "Sight.h"
#include "PlayerCamera.h"
#include "ColliderGM.h"
#include "GM1.h"
#include "GM2.h"
Player::Player()
{
	position = Vector3(0.0f,0.0f,-1000.0f);
	modelRender.Init("Assets/modelData/Player/Player_Zup_NoseMinusY.tkm");
	Quaternion rot;
//	PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	modelRender.SetPosition(position);
	modelRender.Update();
}
Player::~Player()
{

}
bool Player::Start()
{
	// ▼BoxColliderの生成
	boxCollider.Create(Vector3(280.0f, 60.0f, 240.0f));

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
	Quaternion rot;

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
	if (!GM1::isPlaying && !GM2::isPlaying)
	{
		return;
	}

	// ▼移動・回転前の情報を保存
	Vector3 oldPosition = position;
	Quaternion oldRotation = modelRot;

	// ▼通常操作
	if (inputEnabled)
	{
		Attack();
		AutoReload(); // ▼今回追加
		Move();
		Tilet();
	}
	// ▼強制急加速
	else if (isAcceleration)
	{
		Acceleration();
	}

	// ▼コライダー同期
	SyncCollider();

	if (!isAcceleration &&
		ColliderGM::CheckPlayerCube(this))
	{
		position = oldPosition;
		modelRot = oldRotation;

		SyncCollider();
	}
	

	// ▼モデル更新
	modelRender.SetPosition(position);
	modelRender.SetRotation(modelRot);
	modelRender.Update();
}
// ▼弾倉取得
void Player::AddMagazine()
{
	magazineCount++;
}
// ▼自動リロード
void Player::AutoReload()
{
	// 弾切れ且つ予備弾倉がある場合
	if (shotCount >= MAX_BULLETS && magazineCount > 0)
	{
		magazineCount--;
		shotCount = 0;
	}
}
void Player::Attack()
{
	if (!inputEnabled)
	{
		fireRequested = false;
		return;
	}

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
	bulletPos.x = camera->target.x+ sight->position.x * scale;

	bulletPos.y = camera->target.y+ sight->position.y * scale;

	//bulletPos.y = camera->target.y + sight->position.y;
	//bulletPos.x = camera->target.x + sight->position.x;
	/*bulletPos.z = position.z;*/
	bulletPos.z =
		position.z - camera->cameraDistance * 0.5f;
	
	// 弾の生成
	//PlayerBullet* bullet = NewGO<PlayerBullet>(0);
	PlayerBullet* bullet =NewGO<PlayerBullet>(0, "playerBullet");

	bullet->Initialize(bulletPos);
	// 初期座標を渡す
	//bullet->Attack(bulletPos);
	// 発射数を加算
	shotCount++;
}
void Player::Move()
{
	float stickX = 0.0f;
	float stickY = 0.0f;

	if (inputEnabled)
	{
		stickX = g_pad[0]->GetLStickXF();
		stickY = g_pad[0]->GetLStickYF();
	}

	float speed = 400.0f;
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	Vector3 moveSpeed;

	moveSpeed.x = stickX * speed;
	moveSpeed.y = stickY * speed;
	moveSpeed.z = forwardSpeed;
	// ▼X方向
	StageMove(Vector3(
		moveSpeed.x * deltaTime,
		0.0f,
		0.0f));

	// ▼Y方向
	StageMove(Vector3(
		0.0f,
		moveSpeed.y * deltaTime,
		0.0f));

	// ▼Z方向
	StageMove(Vector3(
		0.0f,
		0.0f,
		moveSpeed.z * deltaTime));

	HeightLimit();
}
void Player::Tilet()
{
	

	float stickY = 0.0f;
	float stickX = 0.0f;

	if (inputEnabled)
	{
		stickY = g_pad[0]->GetLStickYF();
		stickX = g_pad[0]->GetLStickXF();
	}
	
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
	//合成
	/*modelRot = pitchRot * rollRot;*/
}
void Player::Acceleration()
{
	float deltaTime =
		g_gameTime->GetFrameDeltaTime();

	forwardSpeed += accelerationPower * deltaTime;

	// ▼最高速度制限
	if (forwardSpeed > maxForwardSpeed)
	{
		forwardSpeed = maxForwardSpeed;
	}

	// ▼強制前進
	position.z += forwardSpeed * deltaTime;
}
void Player::HeightLimit()
{
	if (!isHeightLimit)
	{
		return;
	}

	if (position.y > 350.0f)
	{
		position.y = 350.0f;
	}

	//if (position.y < -350.0f)
	//{
	//	position.y = -350.0f;
	//}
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
void Player::StageMove(const Vector3& displacement)
{
	Vector3 oldPosition = position;

	position += displacement;

	HeightLimit();
	SyncCollider();

	if (ColliderGM::CheckPlayerStage(this))
	{
		position = oldPosition;
		SyncCollider();
	}
}
void Player::Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}