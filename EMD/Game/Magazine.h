#pragma once
class Player;
class Magazine:public IGameObject 
{
public:
	Magazine();
	~Magazine();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	ModelRender model;
	Vector3 position;
	Player* player;
	// ▼弾倉取得距離
	float pickupDistance = 300.0f;
	// ▼後方デスポーン距離
	float deleteDistance = 600.0f;
};

