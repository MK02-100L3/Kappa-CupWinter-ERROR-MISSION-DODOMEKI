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
#include "Magazine.h"

bool GM1::isPlaying = false;

GM1::GM1()
{
	


}

GM1::~GM1()

{

}

bool GM1:: Start()

{
	//magazine = NewGO<Magazine>(0);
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

	// ▼初回生成を解禁直後に行う
	isWhiteCellSpawn = true;
	isHelTSpawn = false;
	isCubeSpawn = false;
	whiteCellSpawnTimer = whiteCellSpawnInterval;
	helTSpawnTimer = helTSpawnInterval;
	cubeSpawnTimer = cubeSpawnInterval;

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
		stages[i]->position = Vector3(0.0f,0.0f,mainStageZ + STAGE_LENGTH * i);

	}



	Timer.SetPosition({ 0.0f,500.0f,0.0f });
	Timer.SetColor(g_vec4White);

	HP1.SetPosition({ 650.0f,-200.0f,0.0f });
	HP1.SetColor(g_vec4White);

	HP2.SetPosition({ 0.0f,400.0f,0.0f });
	HP2.SetColor(g_vec4White);

	ScoreUI.SetPosition({ -650.0f, 400.0f, 0.0f });
	ScoreUI.SetColor(g_vec4White);

	model1.SetPosition({300.0f,500.0f,0.0f });
	model1.SetColor(g_vec4White);

	// ▼弾倉数UI
	MagazineUI.SetPosition({ 650.0f, -250.0f, 0.0f });
	MagazineUI.SetColor(g_vec4White);
	////////////////////

	return true;

}

void GM1::Update()
{
	// ▼転送中は時間も生成処理も停止
	if (!isPlaying || isWaitingTransfer || player == nullptr)
	{
		return;
	}

	if (sky != nullptr)
	{
		sky->SetPosition(g_camera3D->GetPosition());
	}

	const float deltaTime = g_gameTime->GetFrameDeltaTime();
	Time += deltaTime;

	// ▼撃破・後方通過による削除
	UpdateEnemies();

	// ▼死亡後は新しいEnemyを生成しない
	if (player->HP <= 0.0f)
	{
		Finish(false);
		return;
	}

	UpdateCubes();

	// ▼出現条件と生成
	UpdateSpawnFlags();
	SpawnEnemies(deltaTime);

	// ▼無限廊下の再配置（既存処理）
	for (int i = 0; i < STAGE_MAX; i++)
	{
		if (stages[i] == nullptr)
		{
			continue;
		}
		float endZ = stages[i]->position.z + STAGE_LENGTH;
		while (endZ < player->position.z - 600.0f)
		{
			stages[i]->position.z += STAGE_LENGTH * STAGE_MAX;
			endZ = stages[i]->position.z + STAGE_LENGTH;
		}
	}
}

void GM1::UpdateSpawnFlags()
{
	isWhiteCellSpawn = true;
	isHelTSpawn = (Time >= HEL_T_START_TIME);
	isCubeSpawn = (Time >= CUBE_START_TIME);
}
//void GM1::UpdateSpawnFlags()
//{
//	isWhiteCellSpawn = false;
//	isHelTSpawn = false;
//	isCubeSpawn = true;
//}

// ▼Targetと同様、空間内のX/YとPlayer前方のZを使う
Vector3 GM1::RandomSpawnPosition(bool isCube)
{
	Vector3 pos;
	// Cubeは大きいため、仮に生成範囲を狭くする
	pos.x = static_cast<float>(isCube ? rand() % 401 - 200 : rand() % 601 - 300);
	pos.y = static_cast<float>(isCube ? rand() % 101 - 50 : rand() % 401 - 200);
	pos.z = player->position.z + static_cast<float>(1500 + rand() % 501);
	return pos;
}

void GM1::SpawnEnemies(float deltaTime)
{
	// ▼空き枠がなければ次のフレーム以降に再確認する
	// タイマーは間隔を超えて蓄積させない
	if (isWhiteCellSpawn)
	{
		whiteCellSpawnTimer += deltaTime;
		if (whiteCellSpawnTimer >= whiteCellSpawnInterval)
		{
			whiteCellSpawnTimer = whiteCellSpawnInterval;
			if (SpawnWhiteCell())
			{
				whiteCellSpawnTimer = 0.0f;
			}
		}
	}

	if (isHelTSpawn)
	{
		helTSpawnTimer += deltaTime;
		if (helTSpawnTimer >= helTSpawnInterval)
		{
			helTSpawnTimer = helTSpawnInterval;
			if (SpawnHelT())
			{
				helTSpawnTimer = 0.0f;
			}
		}
	}

	if (isCubeSpawn)
	{
		cubeSpawnTimer += deltaTime;
		if (cubeSpawnTimer >= cubeSpawnInterval)
		{
			cubeSpawnTimer = cubeSpawnInterval;
			if (SpawnCube())
			{
				cubeSpawnTimer = 0.0f;
			}
		}
	}
}

bool GM1::SpawnWhiteCell()
{
	for (int i = 0; i < WHITE_CELL_MAX; i++)
	{
		if (whiteCells[i] != nullptr)
		{
			continue;
		}
		WhiteCell* cell = NewGO<WhiteCell>(0);
		cell->position = RandomSpawnPosition(false);
		cell->player = player;
		cell->Time = 0.0f;
		cell->modelRender.SetPosition(cell->position);
		cell->modelRender.Update();
		whiteCells[i] = cell;
		return true;
	}
	return false;
}

bool GM1::SpawnHelT()
{
	for (int i = 0; i < HEL_T_MAX; i++)
	{
		if (helTs[i] != nullptr)
		{
			continue;
		}
		HelT* enemy = NewGO<HelT>(0);
		enemy->position = RandomSpawnPosition(false);
		enemy->player = player;
		enemy->moved = 0.0f;
		enemy->modelRender.SetPosition(enemy->position);
		enemy->modelRender.Update();
		helTs[i] = enemy;
		return true;
	}
	return false;
}

bool GM1::SpawnCube()
{
	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] != nullptr)
		{
			continue;
		}
		Cube* cube = NewGO<Cube>(0);
		cube->position = RandomSpawnPosition(true);
		cube->player = player;
		cube->isHeightLimit = true;
		cube->modelRender.SetPosition(cube->position);
		cube->modelRender.Update();
		cubes[i] = cube;
		return true;
	}
	return false;
}

void GM1::UpdateEnemies()
{
	const float deleteZ = player->position.z - ENEMY_DELETE_DISTANCE;

	// ▼白血球型
	for (int i = 0; i < WHITE_CELL_MAX; i++)
	{
		WhiteCell* cell = whiteCells[i];
		if (cell == nullptr)
		{
			continue;
		}

		const bool isKilled = (cell->HP <= 0.0f);
		const bool isPassed = (cell->position.z < deleteZ);
		if (!isKilled && !isPassed)
		{
			continue;
		}

		// ▼撃破時だけ加点（弾倉ドロップも後でここに追加）
		if (isKilled)
		{
			whiteCellKillCount++;
			score += 100;

			// ▼Magazine生成
			Magazine* item = NewGO<Magazine>(0);

			// ▼撃破されたEnemyの直下
			item->position = cell->position;
			item->position.y -= 100.0f;
			item->position.z += 800.0f;
			if (item->position.z < player->position.z + 800.0f)
			{
				item->position.z = player->position.z + 800.0f;
			}
			// ▼モデルへの反映
			item->model.SetPosition(item->position);
			item->model.Update();
		}
		// ▼Cubeが削除対象を参照していたら先に解除
		for (int j = 0; j < CUBE_MAX; j++)
		{
			if (cubes[j] != nullptr && cubes[j]->whiteCell == cell)
			{
				cubes[j]->whiteCell = nullptr;
				cubes[j]->isHitWhiteCell = false;
			}
		}

		DeleteGO(cell);
		whiteCells[i] = nullptr;
	}

	// ▼ヘルT型
	for (int i = 0; i < HEL_T_MAX; i++)
	{
		HelT* enemy = helTs[i];

		if (enemy == nullptr)
		{
			continue;
		}

		const bool isKilled = (enemy->HP <= 0.0f);
		const bool isPassed = (enemy->position.z < deleteZ);

		if (!isKilled && !isPassed)
		{
			continue;
		}

		// ▼撃破時のみ加点・弾倉生成
		if (isKilled)
		{
			helTKillCount++;
			score += 300;

			// ▼弾倉生成
			Magazine* item = NewGO<Magazine>(0);

			// ▼生成座標
			item->position = enemy->position;
			item->position.y -= 100.0f;
			item->position.z += 800.0f;

			// ▼Playerの前方への補正
			if (item->position.z < player->position.z + 800.0f)
			{
				item->position.z = player->position.z + 800.0f;
			}

			// ▼モデルに座標を反映
			item->model.SetPosition(item->position);
			item->model.Update();
		}

		// ▼Cubeの参照解除
		for (int j = 0; j < CUBE_MAX; j++)
		{
			if (cubes[j] != nullptr && cubes[j]->helT == enemy)
			{
				cubes[j]->helT = nullptr;
				cubes[j]->isHithelT = false;
			}
		}

		// ▼Enemy削除
		DeleteGO(enemy);
		helTs[i] = nullptr;
	}
}

void GM1::UpdateCubes()
{
	const float deleteZ = player->position.z - ENEMY_DELETE_DISTANCE;
	for (int i = 0; i < CUBE_MAX; i++)
	{
		Cube* cube = cubes[i];
		if (cube == nullptr)
		{
			continue;
		}

		if (cube->position.z < deleteZ)
		{
			DeleteGO(cube);
			cubes[i] = nullptr;
			continue;
		}

		// ▼既存Cubeの単体参照方式を暫定流用
		// 各種類につき接触中の1体を登録する
		cube->isHitPlayer = false;
		cube->isHitWhiteCell = false;
		cube->isHithelT = false;
		cube->whiteCell = nullptr;
		cube->helT = nullptr;
		colliderGM.PlayerCube(player, cube);

		for (int j = 0; j < WHITE_CELL_MAX; j++)
		{
			if (whiteCells[j] == nullptr)
			{
				continue;
			}
			colliderGM.CubeWhiteCell(cube, whiteCells[j]);
			if (cube->isHitWhiteCell)
			{
				cube->whiteCell = whiteCells[j];
				break;
			}
		}
		for (int j = 0; j < HEL_T_MAX; j++)
		{
			if (helTs[j] == nullptr)
			{
				continue;
			}
			colliderGM.CubeHelT(cube, helTs[j]);
			if (cube->isHithelT)
			{
				cube->helT = helTs[j];
				break;
			}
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



	// ▼ゲーム終了による削除：加点なし
	for (int i = 0; i < WHITE_CELL_MAX; i++)
	{
		if (whiteCells[i] != nullptr)
		{
			DeleteGO(whiteCells[i]);
			whiteCells[i] = nullptr;
		}
	}
	for (int i = 0; i < HEL_T_MAX; i++)
	{
		if (helTs[i] != nullptr)
		{
			DeleteGO(helTs[i]);
			helTs[i] = nullptr;
		}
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
	// ▼弾倉数表示
	swprintf_s(text, L"MAGAZINE: %d", player->magazineCount);
	MagazineUI.SetText(text);
	MagazineUI.Draw(rc);


	swprintf_s(text, L"SCORE: %d", score);
	ScoreUI.SetText(text);
	ScoreUI.Draw(rc);

	///////////

	swprintf_s(text, L"X:%0.1f"" Y:%0.1f"" Z:%0.1f",player->position.x, player->position.y, player->position.z);
	model1.SetText(text);
	model1.Draw(rc);
	swprintf_s(text, L"AMMO: %d / %d  STOCK: %d",
		player->MAX_BULLETS - player->shotCount,
		player->MAX_BULLETS,
		player->magazineCount);

	MagazineUI.SetText(text);
	MagazineUI.Draw(rc);
}