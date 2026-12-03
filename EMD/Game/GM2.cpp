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
#include "Gate.h"
#include "ControlTower.h"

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
	sky->SetScale(400.0f);
	dodo1 = NewGO<Dodo1>(1);
	player = NewGO<Player>(0);
	player->SetName("player");
	Camera = NewGO<PlayerCamera>(0, "camera");
	//stage = NewGO<Stage>(0, "stage");
	//control = NewGO<ControlTower>(0);
	

	// ▼ステージの初期配置
//// ▼ステージの初期配置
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

	//gate = NewGO<Gate>(0);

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
void GM2::SpawnGate()
{
	// ▼二重生成防止
	if (gate != nullptr || player == nullptr)
	{
		return;
	}

	// ▼最も奥にあるStageの終端を探す
	float maxZ = player->position.z;
	bool found = false;

	for (int i = 0; i < STAGE_MAX; i++)
	{
		if (stages[i] == nullptr)
		{
			continue;
		}

		float endZ =
			stages[i]->position.z + STAGE_LENGTH;

		if (endZ > maxZ)
		{
			maxZ = endZ;
			found = true;
		}
	}

	if (!found)
	{
		return;
	}

	// ▼扉と停止位置の確定
	gateZ = maxZ;
	stopZ = gateZ - stopDistance;

	// ▼扉の生成
	gate = NewGO<Gate>(0);

	gate->position1 =
		Vector3(0.0f, 0.0f, gateZ);

	gate->position2 =
		Vector3(0.0f, 0.0f, gateZ);

	// ▼無限廊下の再配置停止
	isStageLoop = false;
}
void GM2::Update()
{
	if (!isPlaying)
	{
		return;
	}

	const float deltaTime = g_gameTime->GetFrameDeltaTime();
	Time += deltaTime;
	// ▼SkyCubeをカメラに追従
	if (sky != nullptr)
	{
		sky->SetPosition(g_camera3D->GetPosition());
	}
	// ==================================================
	// 1. 共通処理：Cubeの衝突判定
	// ==================================================
	// ▼急加速中はCubeとの接触判定を行わない
	if (player != nullptr &&
		!player->isAcceleration)
	{
		for (int i = 0; i < CUBE_MAX; i++)
		{
			if (cubes[i] == nullptr)
			{
				continue;
			}

			colliderGM.PlayerCube(player, cubes[i]);
		}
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

			if (control != nullptr)
			{
				int index = control->logIndex;

				if (index >= 9)
				{
					dodo1->EmergencyMessage(4);
				}
				else if (index >= 7)
				{
					dodo1->EmergencyMessage(3);
				}
				else if (index >= 5)
				{
					dodo1->EmergencyMessage(2);
				}
				else if (index >= 3)
				{
					dodo1->EmergencyMessage(1);
				}
				else if (index >= 1)
				{
					dodo1->EmergencyMessage(0);
				}
			}

			break;
		}
	}

	// ==================================================
// 4. 共通処理：無限廊下
// ==================================================
	if (isStageLoop)
	{
		for (int i = 0; i < STAGE_MAX; i++)
		{
			if (stages[i] == nullptr)
			{
				continue;
			}

			float endZ =
				stages[i]->position.z + STAGE_LENGTH;

			while (endZ < player->position.z - 600.0f)
			{
				stages[i]->position.z +=
					STAGE_LENGTH * STAGE_MAX;

				endZ =
					stages[i]->position.z + STAGE_LENGTH;
			}
		}
	}

	// ▼射撃訓練終了後に扉を生成
	if (isShootingComplete && gate == nullptr)
	{
		SpawnGate();
	}
	// ▼扉との距離を計算
// ▼扉との距離を計算
	if (gate != nullptr &&
		player != nullptr &&
		player->inputEnabled)
	{
		float distance =
			gateZ - player->position.z;

		if (distance <= stopDistance)
		{
			// ▼Player停止
			player->inputEnabled = false;
			player->fireRequested = false;

			// ▼管制塔の通信開始
		// ▼管制塔の通信開始
			if (control == nullptr)
			{
				control = NewGO<ControlTower>(0);

				state = TutorialState::Error; // 追加
			}
		}
	}
	// ▼管制塔のログ終了
	if (control != nullptr &&
		control->isLogComplete)
	{
		DeleteGO(control);
		control = nullptr;

		isControlComplete = true;
	}

	// ▼ウィンドウ消滅後に扉を開放
	if (isControlComplete &&
		gate != nullptr &&
		!gate->isOpen)
	{
		gateWaitTimer += deltaTime;

		if (gateWaitTimer >= gateWaitTime)
		{
			gate->isOpen = true;
		}
	}

	// ▼扉の開放完了後に急加速
	if (gate != nullptr &&
		player != nullptr &&
		gate->isOpenComplete &&
		!player->isAcceleration &&
		!player->inputEnabled)
	{
		// ▼強制急加速
		player->isHeightLimit = false;
		player->isAcceleration = true;

		// ▼ドドメキの悲鳴
		if (dodo1 != nullptr)
		{
			dodo1->EmergencyMessage(5);
		}

		// ▼電脳空間用Cube生成
		SpawnCubes();
	}

	// ▼急加速中のCube再配置
	if (player != nullptr &&
		player->isAcceleration)
	{
		UpdateCubes();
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
Vector3 GM2::RandomCubePosition()
{
	Vector3 pos;

	// ▼左右：Player基準±2500
	pos.x = player->position.x +
		static_cast<float>(rand() % 5001 - 2500);

	// ▼上下：Player基準±2500
	pos.y = player->position.y +
		static_cast<float>(rand() % 5001 - 2500);

	// ▼前方：2000～8000
	pos.z = player->position.z +
		static_cast<float>(rand() % 6001 + 2000);

	return pos;
}
void GM2::SpawnCubes()
{
	if (player == nullptr)
	{
		return;
	}

	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] != nullptr)
		{
			continue;
		}

		cubes[i] = NewGO<Cube>(0);

		cubes[i]->player = player;

		cubes[i]->position = RandomCubePosition();

		// ▼高さ制限解除
		cubes[i]->isHeightLimit = false;
	}
}
void GM2::UpdateCubes()
{
	if (player == nullptr)
	{
		return;
	}

	for (int i = 0; i < CUBE_MAX; i++)
	{
		Cube* cube = cubes[i];

		if (cube == nullptr)
		{
			continue;
		}

		// ▼Playerの後方に行った場合
		if (cube->position.z <
			player->position.z - 1500.0f)
		{
			// ▼前方のランダム座標へ再配置
			cube->position = RandomCubePosition();

			// ▼移動状態をリセット
			cube->moved = 0.0f;
			cube->C = rand() % 6 + 1;

			cube->displacement =
				Vector3(0.0f, 0.0f, 0.0f);

			// ▼接触状態をリセット
			cube->isHitPlayer = false;
			cube->isHitWhiteCell = false;
			cube->isHithelT = false;

			// ▼コライダー同期
			cube->SyncCollider();

			// ▼モデル同期
			cube->modelRender.SetPosition(cube->position);
			cube->modelRender.Update();
		}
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