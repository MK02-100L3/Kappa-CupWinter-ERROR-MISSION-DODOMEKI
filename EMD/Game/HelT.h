#pragma once
class Player;
class EnemyBullet;
class HelT :public IGameObject
{
public:
	HelT();
	~HelT();
	bool Start();
	void Idle();
	void Move();
	void Update();
	void Attack();
	// 射撃管理
	void AttackControl();
	//

	void Render(RenderContext& rc);

	Vector3 position;
	ModelRender modelRender;

	Player* player = nullptr;
	EnemyBullet* Bullet = nullptr;
	bool isMove = false;
	//bool hasTestShot = false;
	float moved=0.0f;
	Vector3 displacement = Vector3(0.0f, 0.0f, 0.0f);
	int C = 1;
	BoxCollider boxCollider;
	RigidBody rigidBody;

	Quaternion helTRot;

	void SyncCollider();
	// 射撃関連
	float attackTimer = 0.0f;
	float attackInterval = 0.5f;

	// 弾数関連
	static constexpr int MAX_AMMO = 5;
	int ammo = MAX_AMMO;

	// リロード関連
	bool isReload = false;
	float reloadTimer = 0.0f;
	float reloadInterval = 5.0f;
	float HP = 100.0f;
};

