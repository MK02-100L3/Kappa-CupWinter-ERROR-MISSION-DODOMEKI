#pragma once
class Player;
class Sight;
#pragma once

class PlayerBullet : public IGameObject
{
public:
    PlayerBullet() {}
    ~PlayerBullet() {}

    bool Start();
    void Update();

    void Initialize(const Vector3& startPosition);
    void Move();
    void Attack();

    void Render(RenderContext& rc);

    ModelRender modelRender;

    Vector3 position = Vector3(0.0f, 0.0f, 0.0f);

    bool isMove = false;
    float moveSpeed = 2000.0f;
    SphereCollider sphereCollider;
    RigidBody rigidBody;

    Quaternion bulletRot;

    void SyncCollider();
    float BulletHP=2.0f;
    float lifeTime = 0.0f;       // 発射からの経過時間
    float maxLifeTime = 5.0f;    // 弾の寿命
    float attackPower = 10.0f;
};

