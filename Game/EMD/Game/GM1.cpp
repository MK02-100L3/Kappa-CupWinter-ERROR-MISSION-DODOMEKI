#include "stdafx.h"
#include "GM1.h"
#include "Player.h"
#include "PlayerCamera.h"
#include "Cube.h"
#include "WhiteCell.h"
#include "HelT.h"
#include "Sight.h"
#include "PlayerBullet.h"
#include "EnemyBullet.h"
#include "ColliderGM.h"
GM1::GM1()
{

}
GM1::~GM1()
{
}
bool GM1:: Start()
{
	player = NewGO<Player>(0);
	player->SetName("player");
	Camera = NewGO<PlayerCamera>(0,"camera");
	cubes = NewGO<Cube>(0);
	//cubes->whiteCell = whiteCell;
	//CubePosition[i]
	whiteCell = NewGO<WhiteCell>(0);
	cubes->whiteCell = whiteCell;
	helT = NewGO<HelT>(0);
	cubes->helT = helT;
	sight = NewGO<Sight>(0,"sight");
	bullet = NewGO<PlayerBullet>(0);
	//Ebullet = NewGO<EnemyBullet>(0);

	Timer.SetPosition({ 0.0f,500.0f,0.0f });
	Timer.SetColor(g_vec4White);
	HP1.SetPosition({ 650.0f,-200.0f,0.0f });
	HP1.SetColor(g_vec4White);
	HP2.SetPosition({ 0.0f,400.0f,0.0f });
	HP2.SetColor(g_vec4White);
	///////////////////////
	model1.SetPosition({ 700.0f,400.0f,0.0f });
	model1.SetColor(g_vec4White);
	model1.SetText(L"X.+:sticLX");
	model2.SetPosition({ 700.0f,300.0f,0.0f });
	model2.SetColor(g_vec4White);
	model2.SetText(L"Y.+:sticLY");
	model3.SetPosition({ 700.0f,200.0f,0.0f });
	model3.SetColor(g_vec4White);
	model3.SetText(L"shoot:LB/RB");
	model4.SetPosition({ 600.0f,100.0f,0.0f });
	model4.SetColor(g_vec4White);
	model4.SetText(L"Z.+&Z.-:X or B");
	model5.SetPosition({ 700.0f,0.0f,0.0f });
	model5.SetColor(g_vec4White);
	model5.SetText(L"Tilet:Aouto");
	////////////////
	model6.SetPosition({ -900.0f,400.0f,0.0f });
	model6.SetColor(g_vec4Yellow);
	model6.SetText(L"Cube:Move");
	model7.SetPosition({ -900.0f,400.0f,0.0f });
	model7.SetColor(g_vec4White);
	model7.SetText(L"Cube:Stop");
	//////////////////
	model7.SetPosition({ -900.0f,300.0f,0.0f });
	model7.SetColor(g_vec4White);
	model7.SetText(L"helT:Idel");
	model8.SetPosition({ -900.0f,300.0f,0.0f });
	model8.SetColor(g_vec4Yellow);
	model8.SetText(L"helT:Attack");
	//////////////
	model9.SetPosition({ -900.0f,200.0f,0.0f });
	model9.SetColor(g_vec4White);
	model9.SetText(L"WhiteCell:Idel");
	model10.SetPosition({ -900.0f,200.0f,0.0f });
	model10.SetColor(g_vec4Yellow);
	model10.SetText(L"WhiteCell:Attack");
	//////////////
	model11.SetPosition({ -900.0f,100.0f,0.0f });
	model11.SetColor(g_vec4White);
	//▲Player座標
	//////////////
	model12.SetPosition({ -900.0f,0.0f,0.0f });
	model12.SetColor(g_vec4White);
	//////////////
	model13.SetPosition({300.0f,500.0f,0.0f });
	model13.SetColor(g_vec4White);
	////////////////////
	return true;
}
void GM1::Update()
{
	// ▼白血球型の死亡判定
	if (whiteCell != nullptr)
	{
		if (whiteCell->HP <= 0.0f)
		{
			// ▼Cube側の参照を解除
			cubes->whiteCell = nullptr;
			cubes->isHitWhiteCell = false;

			// ▼白血球型を消滅
			DeleteGO(whiteCell);

			// ▼GM1側の参照を解除
			whiteCell = nullptr;
		}
	}
	// ▼ヘルT型の死亡判定
	if (helT != nullptr)
	{
		if (helT->HP <= 0.0f)
		{
			// ▼Cube側の参照解除
			cubes->helT = nullptr;
			cubes->isHithelT = false;

			// ▼ヘルT型の消滅
			DeleteGO(helT);

			// ▼GM1側の参照解除
			helT = nullptr;
		}
	}
	colliderGM.PlayerCube(player, cubes);
	colliderGM.CubeWhiteCell(cubes, whiteCell);
	colliderGM.CubeHelT(cubes, helT);
	Time += g_gameTime->GetFrameDeltaTime();
}
void GM1::Render(RenderContext& rc)
{
	wchar_t text[400];
	swprintf_s(text, L"Time: %.1f", Time);
	Timer.SetText(text);
	Timer.Draw(rc);
	swprintf_s(text, L"PlayerHP:%0.f", player->HP);
	HP1.SetText(text);
	HP1.Draw(rc);
	swprintf_s(text, L"HP:%0.f", bullet->BulletHP);
	HP2.SetText(text);
	//HP2.Draw(rc);
	///////////
	model1.Draw(rc);
	model2.Draw(rc);
	model3.Draw(rc);
	model4.Draw(rc);
	model5.Draw(rc);
	/////////////
	model6.Draw(rc);
	//▲Idle
	//model7.Draw(rc);
	//////////////////
	if (helT != nullptr)
	{
		if (helT->isMove == false)
		{
			model7.Draw(rc);
		}
		if (helT->isMove == true)
		{
			model8.Draw(rc);
		}
	}
	////////////////
	if (whiteCell != nullptr)
	{
		if (whiteCell->isMove == false)
		{
			model9.Draw(rc);
		}
		else
		{
			model10.Draw(rc);
		}
	}
	///////////////////
	swprintf_s(text, L"reload:%0.1f", helT->reloadTimer);
	model11.SetText(text);
	model11.Draw(rc);
	//////////////
	swprintf_s(text, L"Interval:%0.1f",
		helT->attackTimer);

	model12.SetText(text);
	model12.Draw(rc);

	///////////
	swprintf_s(text, L"X:%0.1f"" Y:%0.1f"" Z:%0.1f",player->position.x, player->position.y, player->position.z);
	model13.SetText(text);
	model13.Draw(rc);
}