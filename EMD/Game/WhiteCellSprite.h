#pragma once
class PlayerSprite;
class WhiteCellSprite:public IGameObject
{
public:
	WhiteCellSprite();
	~WhiteCellSprite();
	bool Start();
	void Update();
	void Move();
	void Idle();
	void Render(RenderContext&rc);
	SpriteRender model;
	bool isMove = false;
	Vector3 EnemyPos;
	PlayerSprite* player = nullptr;
	int IdleDirection = 0;

	// 移動速度
	float IdleSpeed = 150.0f;
	float FollowSpeed = 300.0f;

	// 索敵距離
	float SearchDistance = 400.0f;

	// 移動範囲
	float LimitX = 800.0f;
	float LimitY = 500.0f;
	int C = 1;

	float moved = 0.0f;
	float MoveDistance = 0.0f;
	float moveSpeed = 0.0f;

	Vector3 displacement = Vector3::Zero;
	Vector3 FollowOffset = Vector3::Zero;
	bool IsBack() const
	{
		return Depth < 0.5f;
	}

	void DepthMove();
	void DrawSprite(RenderContext& rc);

	// 奥行き管理
	float Depth = 0.5f;
	float DepthAngle = 0.0f;
	float DepthSpeed = 1.0f;

	// 拡縮範囲
	float MinScale = 0.12f;
	float MaxScale = 0.36f;
};

