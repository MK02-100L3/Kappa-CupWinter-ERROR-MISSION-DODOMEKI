#pragma once
class Player;
class Sight:public IGameObject 
{
public:
	Sight() {}
	~Sight() {}
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);
	SpriteRender Sught;
	Vector3 position;
	Player* player = nullptr;
	Vector3 moveSpeed = Vector3(0.0f, 0.0f, 0.0f);

};

