#pragma once
class EnemyBullet:public IGameObject
{
public:
	EnemyBullet(){}
	~EnemyBullet(){}

	bool Start();
	void Update();
	void Initialize(const Vector3& startPosition, const Vector3& fireDirection);
	void Move();
	void Attck();
	void Render(RenderContext& rc);
	ModelRender modelRender;
	Vector3 position;
	float moveSpeed = 600.0f;
	float lifeTime = 0.0f;
	float maxLifeTime = 5.0f;
	Vector3 direction = Vector3(0.0f, 0.0f, -1.0f);

	SphereCollider sphereCollider;
	RigidBody rigidBody;

	Quaternion bulletRot;
	bool isMove = false;
	void SyncCollider();

};

