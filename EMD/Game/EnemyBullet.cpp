#include "stdafx.h"
#include "EnemyBullet.h"
#include "ColliderGM.h"
#include "Player.h"
#include "GM1.h"
bool EnemyBullet::Start()
{
	modelRender.Init("Assets/modelData/Bullet/Bullet.tkm");

	return true;
}
void EnemyBullet::Initialize(
    const Vector3& startPosition,
    const Vector3& fireDirection)
{
    // ▼二重生成防止
    if (isMove)
    {
        return;
    }

    position = startPosition;
    direction = fireDirection;
    lifeTime = 0.0f;

    // ▼SphereCollider生成
    sphereCollider.Create(45.0f);

    // ▼回転設定
    bulletRot.SetRotationDegY(0.0f);

    // ▼RigidBody生成
    RigidBodyInitData rbInfo{};

    rbInfo.pos = position;
    rbInfo.rot = bulletRot;
    rbInfo.collider = &sphereCollider;
    rbInfo.mass = 0.0f;
    rbInfo.restitution = 0.0f;

    rigidBody.Init(rbInfo);

    btRigidBody* body = rigidBody.GetBody();

    // ▼ID登録
    body->setUserIndex(ID_EBullet);

    // ▼Kinematic化
    int flags = body->getCollisionFlags();

    flags &= ~btCollisionObject::CF_STATIC_OBJECT;
    flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

    body->setCollisionFlags(flags);

    // ▼スリープ無効化
    body->setActivationState(DISABLE_DEACTIVATION);

    // ▼初期化完了
    isMove = true;
}
void EnemyBullet::Update()
{
    if (!GM1::isPlaying)
    {
        DeleteGO(this);
        return;
    }
    if (!isMove)
    {
        return;
    }

    lifeTime += g_gameTime->GetFrameDeltaTime();

    if (lifeTime >= maxLifeTime)
    {
        DeleteGO(this);
        return;
    }

    Move();
    SyncCollider();

    // ▼Playerとの衝突判定
    if (ColliderGM::CheckEnemyBulletPlayer(this))
    {
        Player* player = FindGO<Player>("player");

        if (player != nullptr)
        {
            player->HP -= 10.0f;
        }

        // ▼命中した弾を消滅
        DeleteGO(this);
        return;
    }

    modelRender.SetPosition(position);
    modelRender.Update();
}

void EnemyBullet::Move()
{
	float deltaTime =
		g_gameTime->GetFrameDeltaTime();

	float step = moveSpeed * deltaTime;

	position.x += direction.x * step;
	position.y += direction.y * step;
	position.z += direction.z * step;
}
void EnemyBullet::SyncCollider()
{
    rigidBody.SetPositionAndRotation(
        position,
        bulletRot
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
void EnemyBullet::Render(RenderContext& rc)
{
	if (isMove)
	{
		modelRender.Draw(rc);
	}
}