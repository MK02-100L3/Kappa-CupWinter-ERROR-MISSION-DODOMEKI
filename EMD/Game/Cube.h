#pragma once
class WhiteCell;
class Player;
class HelT;
class PlayerBullet;
class Cube:public IGameObject
{
public:
	Cube();
	~Cube();
	bool Start();
	void Update();
	void Move();
	void PlayerPush();
	void WhiteCellPusu();
	void HelTPush();
	void Render(RenderContext& rc);
	ModelRender modelRender;
	Vector3 position;
	int C;
	BoxCollider boxCollider;
	RigidBody rigidBody;

	Quaternion cubeRot;

	void SyncCollider();

	Player* player=nullptr;
	WhiteCell* whiteCell=nullptr;
	HelT* helT = nullptr;
	PlayerBullet* bullet = nullptr;

	bool isHitPlayer = false;
	Vector3 displacement = Vector3(0.0f, 0.0f, 0.0f);
	float moved = 0.0f;

	bool isHitWhiteCell = false;
	bool isHithelT = false;


	bool isHeightLimit = true;
	void HeightLimit();
};

