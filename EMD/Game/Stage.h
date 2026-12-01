#pragma once
class Player;
class Stage :public IGameObject
{
public:
	Stage();
	~Stage();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	ModelRender modelRender;
	Vector3 position;
	PhysicsStaticObject physicsStaticObject;
	Player* player = nullptr;

	bool isDraw = false;
	Vector3 oldPosition;
	void SyncCollider();
	float frontDrawDistance = 1400.0f;
	float backDrawDistance = 900.0f;
};

