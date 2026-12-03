#include "stdafx.h"
#include "GM2.h"
#include "Player.h"
#include "Stage.h"
#include "PlayerCamera.h"
#include "Sight.h"
#include "PlayerBullet.h"
#include "ColliderGM.h"
#include "Cube.h"
#include "TutorialUI.h"
#include "Target.h"
#include "Dodo1.h"

bool GM2::isPlaying = false;
GM2::GM2()
{

}
GM2::~GM2()
{

}
bool GM2::Start()
{
	GM2::isPlaying = true;

	Time = 0.0f;
	sky = NewGO<SkyCube>(0);
	sky->SetType(enSkyCubeType_NightToon);
	sky->SetScale(800.0f);
	dodo1 = NewGO<Dodo1>(0);
	player = NewGO<Player>(0);
	player->SetName("player");
	Camera = NewGO<PlayerCamera>(0, "camera");
	//stage = NewGO<Stage>(0, "stage");
	Vector3 cubePositions[CUBE_MAX] =
	{
		Vector3(0.0f,0.0f, 10000.0f),
		Vector3(800.0f, 100.0f, 100000000.0f),
		Vector3(0.0f, -100.0f, 10000000.0f)
	};

	// ▼Cubeの複数生成
	for (int i = 0; i < CUBE_MAX; i++)
	{
		cubes[i] = NewGO<Cube>(0);

		cubes[i]->position = cubePositions[i];

		cubes[i]->player = player;
	}

	// ▼ステージの初期配置
	for (int i = 0; i < STAGE_MAX; i++)
	{
		stages[i] = NewGO<Stage>(0);

		stages[i]->position = Vector3(
			0.0f,
			0.0f,
			STAGE_LENGTH * i
		);
	}
	sight = NewGO<Sight>(0, "sight");
	bullet = NewGO<PlayerBullet>(0);

	Timer.SetPosition({ 0.0f,500.0f,0.0f });
	Timer.SetColor(g_vec4White);
	HP1.SetPosition({ 650.0f,-200.0f,0.0f });
	HP1.SetColor(g_vec4White);
	HP2.SetPosition({ 0.0f,400.0f,0.0f });
	HP2.SetColor(g_vec4White);

	model1.SetPosition({ 300.0f,500.0f,0.0f });
	model1.SetColor(g_vec4White);
	ScoreUI.SetPosition({ -650.0f, 400.0f, 0.0f });
	ScoreUI.SetColor(g_vec4White);
	
	return true;
}
void GM2::Update()
{
	if (!isPlaying)
	{
		return;
	}

	const float deltaTime = g_gameTime->GetFrameDeltaTime();
	Time += deltaTime;

	// ==================================================
	// 1. 共通処理：Cubeの衝突判定
	// ==================================================
	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] == nullptr)
		{
			continue;
		}

		colliderGM.PlayerCube(player, cubes[i]);
	}

	// ==================================================
	// 2. 状態遷移：条件を判定してstateを変更
	// ==================================================
	const TutorialState previousState = state;

	if (dodo1 != nullptr)
	{
		switch (state)
		{
		case TutorialState::Intro:
			if (dodo1->IsIntroComplete())
			{
				state = TutorialState::Move;
			}
			break;

		case TutorialState::Move:
			if (UI != nullptr &&
				!UI->drawMoveHorizontal &&
				!UI->drawMoveVertical)
			{
				state = TutorialState::Aim;
			}
			break;

		case TutorialState::Aim:
			if (UI != nullptr && UI->IsTutorialComplete())
			{
				state = TutorialState::Fire;
			}
			break;

		case TutorialState::Fire:
			if (targetScore >= 1)
			{
				state = TutorialState::FixedTarget;
			}
			break;

		case TutorialState::FixedTarget:
			if (isMovingTarget)
			{
				state = TutorialState::MovingTarget;
			}
			break;

		case TutorialState::MovingTarget:
			if (isShootingComplete)
			{
				state = TutorialState::Complete;
			}
			break;

		case TutorialState::Complete:
		case TutorialState::Error:
			break;
		}
	}

	// ==================================================
	// 3. 状態別処理：コメント・生成・演出
	// ==================================================
	if (dodo1 != nullptr)
	{
		switch (state)
		{
		case TutorialState::Intro:
			// 自己紹介はDodo1側で進行
			break;

		case TutorialState::Move:
			if (UI == nullptr)
			{
				UI = NewGO<TutorialUI>(0);
			}
			dodo1->TrainingMessage(0);
			break;

		case TutorialState::Aim:
			dodo1->TrainingMessage(1);
			break;

		case TutorialState::Fire:
			// 初回のみ：最初の的を即座に生成させる
			if (previousState != state)
			{
				targetSpawnTimer = targetSpawnInterval;
			}
			dodo1->TrainingMessage(2);
			break;

		case TutorialState::FixedTarget:
			dodo1->TrainingMessage(3);
			break;

		case TutorialState::MovingTarget:
			dodo1->TrainingMessage(4);
			break;

		case TutorialState::Complete:
			dodo1->TrainingMessage(5);
			break;

		case TutorialState::Error:
			// エラー演出は今後実装
			break;
		}
	}

	// ==================================================
	// 4. 共通処理：無限廊下
	// ==================================================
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

	// ==================================================
	// 5. 射撃訓練中の的の生成
	// ==================================================
	switch (state)
	{
	case TutorialState::Fire:
	case TutorialState::FixedTarget:
	case TutorialState::MovingTarget:
		if (!isShootingComplete)
		{
			targetSpawnTimer += deltaTime;

			if (targetSpawnTimer >= targetSpawnInterval)
			{
				SpawnTarget();
				targetSpawnTimer = 0.0f;
			}
		}
		break;

	default:
		break;
	}
}

void GM2::SpawnTarget()
{
	if (player == nullptr)
	{
		return;
	}
	Target* target = NewGO<Target>(0);

	// ▼生成元のGM2を渡す
	target->gm2 = this;

	// ▼生成座標
	target->position.x =
		static_cast<float>(rand() % 601 - 300);

	target->position.y =
		static_cast<float>(rand() % 401 - 200);

	target->position.z =
		player->position.z + 1500.0f;

	// ▼固定的・移動的の切り替え
	target->isMove = isMovingTarget;
}
void GM2::AddTargetScore()
{
	if (isShootingComplete)
	{
		return;
	}

	targetScore++;

	// ▼移動的訓練へ移行
	if (targetScore >= FIXED_SCORE)
	{
		isMovingTarget = true;
	}

	// ▼射撃訓練完了
	if (targetScore >= CLEAR_SCORE)
	{
		isShootingComplete = true;
	}
}
void GM2::Render(RenderContext& rc)
{
	wchar_t text[400];
	swprintf_s(text, L"Time: %.1f", Time);
	Timer.SetText(text);
	Timer.Draw(rc);
	swprintf_s(text, L"PlayerHP:%0.f", player->HP);
	HP1.SetText(text);
	HP1.Draw(rc);
	swprintf_s(text, L"HP:%0.f", bullet->BulletHP);
	HP2.SetText(text); // 現在は描画していない

	// ▼座標表示（デバッグ用）
	swprintf_s(text, L"X:%0.1f"" Y:%0.1f"" Z:%0.1f", player->position.x, player->position.y, player->position.z);
	model1.SetText(text);
	model1.Draw(rc);
	// ▼状態によるUI表示
	switch (state)
	{
	case TutorialState::Fire:
	case TutorialState::FixedTarget:
	case TutorialState::MovingTarget:
	case TutorialState::Complete:

		swprintf_s(text, L"SCORE: %d / %d",
			targetScore, CLEAR_SCORE);

		ScoreUI.SetText(text);
		ScoreUI.Draw(rc);

		break;

	case TutorialState::Error:

		// ▼エラーウィンドウなどを表示予定

		break;

	default:

		break;
	}

}