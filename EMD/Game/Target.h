#pragma once
class GM2;
class Target:public IGameObject
{
public:
	Target();
	~Target();
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);


	ModelRender model;
	Vector3 position;
	Quaternion modelRot;
	bool isMove = true;
	int C;
	Vector3 displacement = Vector3(0.0f, 0.0f, 0.0f);
	float moved = 0.0f;
	// ▼HP
	float HP = 1.0f;
	GM2* gm2 = nullptr;
	// ▼物理
	BoxCollider boxCollider;
	RigidBody rigidBody;

	void SyncCollider();
};

