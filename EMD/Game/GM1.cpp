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
#include "result.h"
#include "Stage.h"
bool GM1::isPlaying = false;
GM1::GM1()
{

}
GM1::~GM1()
{
}
bool GM1:: Start()
{
	isPlaying = true;

	Time = 0.0f;
	score = 0;
	// ▼SkyCube
	if (sky == nullptr)
	{
		sky = NewGO<SkyCube>(0);
		sky->SetType(enSkyCubeType_NightToon);
		sky->SetScale(800.0f);
	}

	whiteCellKillCount = 0;
	helTKillCount = 0;

	// ▼Player
	if (player == nullptr)
	{
		player = NewGO<Player>(0);
		player->SetName("player");
	}

	// ▼Camera
	if (Camera == nullptr)
	{
		Camera = NewGO<PlayerCamera>(0, "camera");
	}
	//stage = NewGO<Stage>(0,"stage");
	//cubes->whiteCell = whiteCell;
	//CubePosition[i]
	if (!isTutorialTransfer)
	{
		whiteCell = NewGO<WhiteCell>(0);
		helT = NewGO<HelT>(0);
	}
	Vector3 cubePositions[CUBE_MAX] =
	{
		Vector3(0.0f,0.0f, 500.0f),
		Vector3(800.0f, 100.0f, 1500.0f),
		Vector3(0.0f, -100.0f, 2000.0f)
	};

	// ▼Cubeの複数生成
	for (int i = 0; i < CUBE_MAX; i++)
	{
		cubes[i] = NewGO<Cube>(0);

		cubes[i]->position = cubePositions[i];
		cubes[i]->position.z += mainStageZ;
		cubes[i]->player = player;
		cubes[i]->whiteCell = whiteCell;
		cubes[i]->helT = helT;
	}

	// ▼Sight
	if (sight == nullptr)
	{
		sight = NewGO<Sight>(0, "sight");
	}

	// ▼PlayerBullet
	if (bullet == nullptr)
	{
		bullet = NewGO<PlayerBullet>(0);
	}

	// ▼ステージの初期配置
	for (int i = 0; i < STAGE_MAX; i++)
	{
		stages[i] = NewGO<Stage>(0);

		stages[i]->position = Vector3(
			0.0f,
			0.0f,
			mainStageZ + STAGE_LENGTH * i
		);
	}
	//sight = NewGO<Sight>(0,"sight");
	//bullet = NewGO<PlayerBullet>(0);
	//Ebullet = NewGO<EnemyBullet>(0);

	Timer.SetPosition({ 0.0f,500.0f,0.0f });
	Timer.SetColor(g_vec4White);
	HP1.SetPosition({ 650.0f,-200.0f,0.0f });
	HP1.SetColor(g_vec4White);
	HP2.SetPosition({ 0.0f,400.0f,0.0f });
	HP2.SetColor(g_vec4White);

	model1.SetPosition({300.0f,500.0f,0.0f });
	model1.SetColor(g_vec4White);
	////////////////////
	return true;
}
void GM1::Update()
{
	if (!isPlaying || isWaitingTransfer)
	{
		return;
	}

	// ▼SkyCubeのカメラ追従
	if (sky != nullptr)
	{
		sky->SetPosition(
			g_camera3D->GetPosition()
		);
	}

	Time += g_gameTime->GetFrameDeltaTime();


	// ▼白血球型の死亡判定
	if (whiteCell != nullptr)
	{
		if (whiteCell->HP <= 0.0f)
		{
			whiteCellKillCount++;
			score += 100;
			for (int i = 0; i < CUBE_MAX; i++)
			{
				if (cubes[i] != nullptr)
				{
					cubes[i]->whiteCell = nullptr;
					cubes[i]->isHitWhiteCell = false;
				}
			}

			DeleteGO(whiteCell);
			whiteCell = nullptr;
		}
	}

	// ▼ヘルT型の死亡判定
	if (helT != nullptr)
	{
		if (helT->HP <= 0.0f)
		{
			helTKillCount++;
			score += 300;

			for (int i = 0; i < CUBE_MAX; i++)
			{
				if (cubes[i] != nullptr)
				{
					cubes[i]->helT = nullptr;
					cubes[i]->isHithelT = false;
				}
			}
			DeleteGO(helT);
			helT = nullptr;
		}
	}

	// ▼ゲームオーバー判定
	if (player->HP <= 0.0f)
	{
		Finish(false);
		return;
	}

	// ▼ゲームクリア判定
	if (!isTutorialTransfer &&
		whiteCell == nullptr &&
		helT == nullptr)
	{
		Finish(true);
		return;
	}

	// ▼既存の衝突判定
// ▼全Cubeの衝突判定
	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] == nullptr)
		{
			continue;
		}

		colliderGM.PlayerCube(player, cubes[i]);

		if (whiteCell != nullptr)
		{
			colliderGM.CubeWhiteCell(
				cubes[i], whiteCell
			);
		}

		if (helT != nullptr)
		{
			colliderGM.CubeHelT(
				cubes[i], helT
			);
		}
	}
	// ▼無限廊下の生成処理
	for (int i = 0; i < STAGE_MAX; i++)
	{
		if (stages[i] == nullptr)
		{
			continue;
		}

		float endZ =
			stages[i]->position.z + STAGE_LENGTH;

		// Playerから十分離れた後方のステージ
		while (endZ < player->position.z - 600.0f)
		{
			// 最前方へ移動
			stages[i]->position.z +=
				STAGE_LENGTH * STAGE_MAX;

			endZ =
				stages[i]->position.z + STAGE_LENGTH;
		}
	}
}
void GM1::Finish(bool isClear)
{
	isPlaying = false;

	// ▼リザルト生成
	result* resultScene = NewGO<result>(0);

	// ▼終了時点の値を渡す
	resultScene->Initialize(
		isClear,
		Time,
		score,
		whiteCellKillCount,
		helTKillCount
	);

	// ▼残存オブジェクトを削除
	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] != nullptr)
		{
			DeleteGO(cubes[i]);
			cubes[i] = nullptr;
		}
	}

	if (whiteCell != nullptr)
	{
		DeleteGO(whiteCell);
		whiteCell = nullptr;
	}

	if (helT != nullptr)
	{
		DeleteGO(helT);
		helT = nullptr;
	}

	if (sight != nullptr)
	{
		DeleteGO(sight);
		sight = nullptr;
	}

	if (Camera != nullptr)
	{
		DeleteGO(Camera);
		Camera = nullptr;
	}

	if (player != nullptr)
	{
		DeleteGO(player);
		player = nullptr;
	}

	// ▼GM1自身を削除
	DeleteGO(this);
}

void GM1::Render(RenderContext& rc)
{
	if (!isPlaying || isWaitingTransfer)
	{
		return;
	}
	wchar_t text[400];
	swprintf_s(text, L"Time: %.1f", Time);
	Timer.SetText(text);
	Timer.Draw(rc);
	swprintf_s(text, L"PlayerHP:%0.f", player->HP);
	HP1.SetText(text);
	HP1.Draw(rc);
	swprintf_s(text, L"HP:%0.f", bullet->BulletHP);
	HP2.SetText(text);

	

	///////////
	swprintf_s(text, L"X:%0.1f"" Y:%0.1f"" Z:%0.1f",player->position.x, player->position.y, player->position.z);
	model1.SetText(text);
	model1.Draw(rc);
}