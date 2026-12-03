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
	static constexpr int MAX_BULLETS = 200;
	bool fireRequested = false;

	float HP = 300.0f;

	bool isHeightLimit = true;
	bool inputEnabled = true;

	float forwardSpeed = 500.0f;
	void StageMove(const Vector3& displacement);
	void HeightLimit();

	// ▼強制急加速
	bool isAcceleration = false;

	float accelerationPower = 1500.0f;
	float maxForwardSpeed = 5000.0f;

	void Acceleration();
};

