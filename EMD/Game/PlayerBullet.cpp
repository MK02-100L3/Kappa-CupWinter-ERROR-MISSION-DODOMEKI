#include "stdafx.h"
#include "PlayerBullet.h"
#include "Sight.h"
#include "Player.h"
#include "WhiteCell.h"
#include "ColliderGM.h"
#include "HelT.h"
#include "GM1.h"
#include "GM2.h"
#include "Target.h"
bool PlayerBullet::Start()
{
    modelRender.Init( "Assets/modelData/Bullet/Bullet.tkm");

    return true;
}

void PlayerBullet::Initialize(
    const Vector3& startPosition)
{
    if (isMove)
    {
        return;
    }

    position = startPosition;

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
    body->setUserIndex(ID_PBullet);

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
void PlayerBullet::Update()
{
    if (!GM1::isPlaying && !GM2::isPlaying)
    {
        DeleteGO(this);
        return;
    }
    if (!isMove)
    {
        return;
    }

    // 発射からの経過時間を加算
    lifeTime += g_gameTime->GetFrameDeltaTime();

    // 寿命に達したら弾を削除
    if (lifeTime >= maxLifeTime)
    {
        DeleteGO(this);
        return;
    }
    if (BulletHP == 0)
    {
        DeleteGO(this);
        return;
    }

    Move();
    SyncCollider();
    // ▼訓練用Targetとの接触判定
    Target* hitTarget =ColliderGM::CheckPlayerBulletTarget(this);

    if (hitTarget != nullptr)
    {
        hitTarget->HP -= attackPower;

        DeleteGO(this);
        return;
    }

    // ▼白血球型との衝突判定
    WhiteCell* hitCell =
        ColliderGM::CheckPlayerBulletWhiteCell(this);

    if (hitCell != nullptr)
    {
        hitCell->HP -= attackPower;

        DeleteGO(this);
        return;
    }

    // ▼ヘルT型との衝突判定
    HelT* hitHelT =ColliderGM::CheckPlayerBulletHelT(this);

    if (hitHelT != nullptr)
    {
        hitHelT->HP -= attackPower;

        DeleteGO(this);
        return;
    }

    // ▼モデル更新
    modelRender.SetPosition(position);
    modelRender.Update();
}

void PlayerBullet::Move()
{
    float deltaTime =
        g_gameTime->GetFrameDeltaTime();

    // +Z方向へ直進
    position.z += moveSpeed * deltaTime;
    //position.y += moveSpeed * deltaTime;
    //position.x += moveSpeed * deltaTime;



}

void PlayerBullet::SyncCollider()
{
    btRigidBody* body = rigidBody.GetBody();

    if (body == nullptr)
    {
        return;
    }

    rigidBody.SetPositionAndRotation(
        position,
        bulletRot
    );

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
void PlayerBullet::Attack()
{
    // 後から接触相手へのダメージ処理を追加
}

void PlayerBullet::Render(RenderContext& rc)
{
    if (isMove)
    {
        modelRender.Draw(rc);
    }
    //Vector3 velocity;
    //velocity.x = 0.0f;
    //velocity.y = 0.0f;
    //velocity.z = moveSpeed;

    //rigidBody.SetLinearVelocity(velocity);

    // 発射済みに切り替える
  //  isMove = true;
}
