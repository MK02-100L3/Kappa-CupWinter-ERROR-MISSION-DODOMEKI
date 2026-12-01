#include "stdafx.h"
#include "TutorialUI.h"
#include "Player.h"
#include "Sight.h"
TutorialUI::TutorialUI()
{

}
TutorialUI::~TutorialUI()
{

}
bool TutorialUI::Start()
{
	sight = FindGO<Sight>("sight");
	player = FindGO<Player>("player");
	L_Right.Init(
		"Assets/Sprite/L2.dds", 120.0f, 120.0f);

	L_Left.Init(
		"Assets/Sprite/L1.dds", 120.0f, 120.0f);

	L_Up.Init(
		"Assets/Sprite/L3.dds", 120.0f, 120.0f);

	L_Down.Init(
		"Assets/Sprite/L4.dds", 120.0f, 120.0f);



	R_Right.Init(
		"Assets/Sprite/R2.dds", 120.0f, 120.0f);

	R_Left.Init(
		"Assets/Sprite/R1.dds", 120.0f, 120.0f);

	R_Up.Init(
		"Assets/Sprite/R3.dds", 120.0f, 120.0f);

	R_Down.Init(
		"Assets/Sprite/R4.dds", 120.0f, 120.0f);
	return true;
}
void TutorialUI::UpdatePosition()
{
	Vector2 screenPos;

	// Playerの3D座標を2D座標に変換
	g_camera3D->CalcScreenPositionFromWorldPosition(screenPos,player->position);

	position.x = screenPos.x;
	position.y = screenPos.y - 100.0f;
	position.z = 0.0f;

	L_Right.SetPosition(position);
	L_Left.SetPosition(position);
	L_Up.SetPosition(position);
	L_Down.SetPosition(position);

	L_Right.Update();
	L_Left.Update();
	L_Up.Update();
	L_Down.Update();
	// ▼Rスティック用UI
	if (sight != nullptr)
	{
		Vector3 aimPosition = sight->position;
		aimPosition.y -= 100.0f;
		aimPosition.z = 0.0f;

		R_Right.SetPosition(aimPosition);
		R_Left.SetPosition(aimPosition);
		R_Up.SetPosition(aimPosition);
		R_Down.SetPosition(aimPosition);

		R_Right.Update();
		R_Left.Update();
		R_Up.Update();
		R_Down.Update();
	}
}
void TutorialUI::Update()
{
	if (player == nullptr)
	{
		player = FindGO<Player>("player");
	}

	if (sight == nullptr)
	{
		sight = FindGO<Sight>("sight");
	}

	if (player == nullptr)
	{
		return;
	}

	ChangeImage();

	if (drawMoveHorizontal || drawMoveVertical)
	{
		Move();
	}
	else if (drawAimHorizontal || drawAimVertical)
	{
		Aim();
	}

	UpdatePosition();
}
void TutorialUI::Move()
{
	float stickX = g_pad[0]->GetLStickXF();
	float stickY = g_pad[0]->GetLStickYF();

	// ▼左右移動訓練
	if (drawMoveHorizontal)
	{
		if (stickX > 0.2f &&
			player->position.x >= 350.0f)
		{
			moveRight = true;
		}

		if (stickX < -0.2f &&
			player->position.x <= -350.0f)
		{
			moveLeft = true;
		}

		if (moveRight && moveLeft)
		{
			drawMoveHorizontal = false;
			drawMoveVertical = true;

			changeTime = 0.0f;
			changeImage = false;
		}
	}

	// ▼上下移動訓練
	else if (drawMoveVertical)
	{
		if (stickY > 0.2f &&
			player->position.y >= 100.0f)
		{
			moveUp = true;
		}

		if (stickY < -0.2f &&
			player->position.y <= -100.0f)
		{
			moveDown = true;
		}

		if (moveUp && moveDown)
		{
			drawMoveVertical = false;
		}
	}
}
void TutorialUI::Aim()
{
	if (sight == nullptr)
	{
		return;
	}

	float stickX = g_pad[0]->GetRStickXF();
	float stickY = g_pad[0]->GetRStickYF();

	// ▼左右照準訓練
	if (drawAimHorizontal)
	{
		if (stickX > 0.2f &&
			sight->position.y >= 100.0f)
		{
			aimRight = true;
		}

		if (stickX < -0.2f &&
			sight->position.y <= -100.0f)
		{
			aimLeft = true;
		}

		if (aimRight && aimLeft)
		{
			drawAimHorizontal = false;
			drawAimVertical = true;

			changeTime = 0.0f;
			changeImage = false;
		}
	}

	// ▼上下照準訓練
	else if (drawAimVertical)
	{
		if (stickY > 0.2f &&
			sight->position.x >= 100.0f)
		{
			aimUp = true;
		}

		if (stickY < -0.2f &&
			sight->position.x <= -100.0f)
		{
			aimDown = true;
		}

		if (aimUp && aimDown)
		{
			drawAimVertical = false;
		}
	}
}
void TutorialUI::ChangeImage()
{
	changeTime += g_gameTime->GetFrameDeltaTime();

	if (changeTime >= 0.5f)
	{
		changeTime -= 0.5f;
		changeImage = !changeImage;
	}
}
void TutorialUI::Render(RenderContext& rc)
{
	// ▼Lスティック左右
	if (drawMoveHorizontal)
	{
		if (moveRight && !moveLeft)
		{
			L_Left.Draw(rc);
		}
		else if (moveLeft && !moveRight)
		{
			L_Right.Draw(rc);
		}
		else if (changeImage)
		{
			L_Right.Draw(rc);
		}
		else
		{
			L_Left.Draw(rc);
		}
	}

	// ▼Lスティック上下
	else if (drawMoveVertical)
	{
		if (moveUp && !moveDown)
		{
			L_Down.Draw(rc);
		}
		else if (moveDown && !moveUp)
		{
			L_Up.Draw(rc);
		}
		else if (changeImage)
		{
			L_Up.Draw(rc);
		}
		else
		{
			L_Down.Draw(rc);
		}
	}

	// ▼Rスティック左右
	else if (drawAimHorizontal)
	{
		if (aimRight && !aimLeft)
		{
			R_Left.Draw(rc);
		}
		else if (aimLeft && !aimRight)
		{
			R_Right.Draw(rc);
		}
		else if (changeImage)
		{
			R_Right.Draw(rc);
		}
		else
		{
			R_Left.Draw(rc);
		}
	}

	// ▼Rスティック上下
	else if (drawAimVertical)
	{
		if (aimUp && !aimDown)
		{
			R_Down.Draw(rc);
		}
		else if (aimDown && !aimUp)
		{
			R_Up.Draw(rc);
		}
		else if (changeImage)
		{
			R_Up.Draw(rc);
		}
		else
		{
			R_Down.Draw(rc);
		}
	}
}