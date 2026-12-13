#pragma once
class Sight;
class PlayerBullet;
class Player:public IGameObject 
{
public:
	Player();
	~Player();
	bool Start();
	void Update();
	void Attack();
	void Move();
	void Tilet();
	void Render(RenderContext& rc);
	ModelRender modelRender;
	Vector3 position;
	BoxCollider boxCollider;
	RigidBody rigidBody;

	Quaternion modelRot;

	void SyncCollider();
	Vector3 bulletPos;

	int shotCount = 0;
	static constexpr int MAX_BULLETS = 50;
	// ▼予備弾倉管理
	int magazineCount = 0;
	void AddMagazine();
	bool fireRequested = false;

	float HP = 5000000000000000000000.0f;

	bool isHeightLimit = true;
	bool inputEnabled = true;

	float forwardSpeed = 500.0f;
	void StageMove(const Vector3& displacement);
	void HeightLimit();

	// ▼強制急加速
	bool isAcceleration = false;

	float accelerationPower = 1500.0f;
	float maxForwardSpeed = 5000.0f;
	// ▼弾倉管理（実装済み）

	// ▼自動リロード（今回追加）
	void AutoReload();

	void Acceleration();
};

