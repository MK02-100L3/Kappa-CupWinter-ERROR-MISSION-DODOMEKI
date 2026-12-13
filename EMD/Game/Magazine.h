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

};

