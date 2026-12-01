#pragma once
class Player;
class Sight;
class TutorialUI:public IGameObject
{
public:
	TutorialUI();
	~TutorialUI();

	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);
	float changeTime = 0.0f;
	bool changeImage = false;
	// ▼DDS
	SpriteRender L_Right;
	SpriteRender L_Left;
	SpriteRender L_Up;
	SpriteRender L_Down;

	Player* player = nullptr;

	bool moveRight = false;
	bool moveLeft = false;
	bool drawMoveHorizontal = true;

	bool moveUp = false;
	bool moveDown = false;
	bool drawMoveVertical = false;
	Vector3 position = Vector3::Zero;

	void ChangeImage();
	void UpdatePosition();

	Sight* sight = nullptr;

	// レティクル左右
	bool aimRight = false;
	bool aimLeft = false;
	bool drawAimHorizontal = true;

	// レティクル上下
	bool aimUp = false;
	bool aimDown = false;
	bool drawAimVertical = false;

	void Aim();

	SpriteRender R_Right;
	SpriteRender R_Left;
	SpriteRender R_Up;
	SpriteRender R_Down;

	bool IsTutorialComplete() const
	{
		return !drawMoveHorizontal
			&& !drawMoveVertical
			&& !drawAimHorizontal
			&& !drawAimVertical;
	}
};

