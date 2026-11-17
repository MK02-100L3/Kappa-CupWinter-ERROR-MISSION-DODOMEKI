#pragma once
class Player;
class WhiteCell:public IGameObject 
{
public:
	WhiteCell();
	~WhiteCell();
	bool Start();
	void Update();
	void Idle();
	void Attack();
	void Render(RenderContext& rc);

	ModelRender modelRender;
	Vector3 position;
	
	Player* player = nullptr;
	Vector3 displacement = Vector3(0.0f, 0.0f, 0.0f);

	float moved = 0.0f;
	bool isMove=false;
	int C;
	float Time;
	BoxCollider boxCollider;
	RigidBody rigidBody;

	Quaternion cellRot;
	float HP = 100.0f;
	void SyncCollider();
};

