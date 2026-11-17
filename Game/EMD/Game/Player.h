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

	float HP = 100.0f;
};

