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
#include "GM1.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
bool GM2::isPlaying = false;
namespace
{
	const Vector3 MAGAZINE(650.0f, 200.0f, 0.0f);
	const Vector3 AMMO(650.0f, 350.0f, 0.0f);

	const Vector3 TIMER_POS(0.0f, 465.0f, 0.0f);
	const Vector3 HP_FRAME_POS(700.0f, 465.0f, 0.0f);
	const Vector3 HP_FILL_POS(515.0f, 465.0f, 0.0f);
	const Vector3 SCORE_POS(-650.0f, 430.0f, 0.0f);
}

// ==================================================
// 基本関数
// ==================================================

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

	// ▼音源登録（ゲームループ中は初回のみ）
	static bool isSoundRegistered = false;
	if (!isSoundRegistered)
	{
		g_soundEngine->ResistWaveFileBank(2, "Assets/Sound/GM2.wav");
		g_soundEngine->ResistWaveFileBank(3, "Assets/Sound/error.wav");
		isSoundRegistered = true;
	}

	// ▼チュートリアルBGM再生
	bgm = NewGO<SoundSource>(0);
	bgm->Init(2);
	bgm->Play(true);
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

	// ▼FontRender初期化
	Timer.SetPosition({ -100.0f, 470.0f, 0.0f });
	Timer.SetColor(g_vec4White);
	Timer.SetText(L"00:00.00");

	ScoreUI.SetPosition({ SCORE_POS.x - 150.0f, SCORE_POS.y + 20.0f, 0.0f });
	ScoreUI.SetColor(g_vec4White);
	ScoreUI.SetText(L"LEFT: 10 / 10");
	// ▼残弾数・予備弾倉数
	AmmoUI.SetPosition({ AMMO.x + 100.0f, AMMO.y, 0.0f });
	AmmoUI.SetColor(g_vec4White);
	AmmoUI.SetText(L"x 00");

	MagazineUI.SetPosition({ MAGAZINE.x + 100.0f, MAGAZINE.y, 0.0f });
	MagazineUI.SetColor(g_vec4White);
	MagazineUI.SetText(L"x 00");

	// ▼弾丸アイコン
	ammo.Init("Assets/Sprite/ammo_icon.dds", 256, 256);
	ammo.SetPosition(AMMO);
	ammo.SetScale(Vector3(0.5f, 0.5f, 1.0f));
	ammo.Update();

	// ▼弾倉アイコン
	magazine.Init("Assets/Sprite/magazine_icon.dds", 256, 256);
	magazine.SetPosition(MAGAZINE);
	magazine.SetScale(Vector3(0.5f, 0.5f, 1.0f));
	magazine.Update();

	// ▼タイマー枠
	TimeBer.Init("Assets/Sprite/Timer.dds", 2172, 724);
	TimeBer.SetPosition(TIMER_POS);
	TimeBer.SetScale(Vector3(0.2f, 0.2f, 1.0f));
	TimeBer.Update();

	// ▼HPバー外枠
	HP.Init("Assets/Sprite/HP.dds", 2172, 724);
	HP.SetPosition(HP_FRAME_POS);
	HP.SetScale(Vector3(0.2f, 0.2f, 1.0f));
	HP.Update();

	// ▼HPバー本体
	HPb.Init("Assets/Sprite/HPber.dds", 2172, 724);
	HPb.SetPivot(Vector2(0.0f, 0.5f));
	HPb.SetPosition(HP_FILL_POS);
	float hpRatio = player != nullptr ? player->HP / 500.0f : 0.0f;
	if (hpRatio < 0.0f) hpRatio = 0.0f;
	if (hpRatio > 1.0f) hpRatio = 1.0f;
	HPb.SetScale(Vector3(0.17f * hpRatio, 0.2f, 1.0f));
	HPb.Update();

	// ▼スコア・ターゲット枠
	Score.Init("Assets/Sprite/Score.dds", 2172, 724);
	Score.SetPosition(SCORE_POS);
	Score.SetScale(Vector3(0.3f, 0.3f, 1.0f));
	Score.Update();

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

				state = TutorialState::Error;

				// ▼チュートリアルBGM停止
				if (bgm != nullptr)
				{
					DeleteGO(bgm);
					bgm = nullptr;
				}

				// ▼緊急警報音をループ再生
				errorSound = NewGO<SoundSource>(0);
				errorSound->Init(3);
				errorSound->Play(true);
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

	// ▼急加速中の転送演出
	if (player != nullptr &&
		player->isAcceleration)
	{
		// ▼転送時間の計測
		transferTimer += deltaTime;

		// ▼本編ステージの先行生成
		if (!isMainStagePrepared &&
			transferTimer >= transferTime)
		{
			mainStageZ =
				player->position.z + mainStageDistance;

			isMainStagePrepared = true;

			// ▼Cubeの再配置停止
			isCubeLoop = false;

			// ▼本編ステージ生成
			PrepareMainStage();
		}

		// ▼Cubeの再配置・削除
		UpdateCubes();

		// ▼本編ステージへの到達判定
		if (isMainStagePrepared &&
			gm1 != nullptr &&
			player->position.z >= mainStageZ)
		{
			TransferToGM1();
			return;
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
	// ▼HPバー更新
	if (player != nullptr)
	{
		float ratio = player->HP / 500.0f;

		if (ratio < 0.0f) ratio = 0.0f;
		if (ratio > 1.0f) ratio = 1.0f;

		Vector3 scale(0.17f, 0.2f, 1.0f);
		scale.x *= ratio;

		HPb.SetScale(scale);
		HPb.Update();
	}
}

void GM2::Render(RenderContext& rc)
{
	if (!isPlaying || player == nullptr)
	{
		return;
	}

	// ▼UIアイコン描画
	ammo.Draw(rc);
	magazine.Draw(rc);
	TimeBer.Draw(rc);
	HP.Draw(rc);
	if (player->HP > 0.0f)
	{
		HPb.Draw(rc);
	}
	wchar_t text[400];

	// ▼残弾数
	swprintf_s(text, L"x %02d", player->MAX_BULLETS - player->shotCount);
	AmmoUI.SetText(text);
	AmmoUI.Draw(rc);

	// ▼予備弾倉数
	swprintf_s(text, L"x %02d", player->magazineCount);
	MagazineUI.SetText(text);
	MagazineUI.Draw(rc);

	// ▼経過時間（分:秒.百分の一秒）
	const int totalCentiseconds = static_cast<int>(Time * 100.0f);

	const int minutes = totalCentiseconds / 6000;
	const int seconds = (totalCentiseconds / 100) % 60;
	const int centiseconds = totalCentiseconds % 100;

	swprintf_s(text, L"%02d:%02d.%02d",
		minutes, seconds, centiseconds);

	Timer.SetText(text);
	Timer.Draw(rc);

	// ▼射撃訓練中のみ残りの的数を表示
	switch (state)
	{
	case TutorialState::Fire:
	case TutorialState::FixedTarget:
	case TutorialState::MovingTarget:
	case TutorialState::Complete:
	{
		Score.Draw(rc);

		int remaining = CLEAR_SCORE - targetScore;
		if (remaining < 0) remaining = 0;

		swprintf_s(text, L"LEFT: %02d / %02d", remaining, CLEAR_SCORE);
		ScoreUI.SetText(text);
		ScoreUI.Draw(rc);
		break;
	}

	default:
		break;
	}
}

// ==================================================
// 射撃訓練
// ==================================================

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

// ==================================================
// 扉生成
// ==================================================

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

// ==================================================
// 電脳空間のCube管理
// ==================================================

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
			// ▼再配置停止中は削除
			if (!isCubeLoop)
			{
				DeleteGO(cube);
				cubes[i] = nullptr;
				continue;
			}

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

// ==================================================
// 本編への遷移
// ==================================================

void GM2::PrepareMainStage()
{
	// ▼二重生成防止
	if (gm1 != nullptr)
	{
		return;
	}

	gm1 = NewGO<GM1>(0);

	// ▼既存オブジェクトの引き継ぎ
	gm1->player = player;
	gm1->Camera = Camera;
	gm1->sky = sky;
	gm1->sight = sight;
	gm1->bullet = bullet;

	// ▼本編ステージの配置基準
	gm1->mainStageZ = mainStageZ;

	// ▼転送中はゲーム進行を停止
	gm1->isTutorialTransfer = true;
	gm1->isWaitingTransfer = true;
}

void GM2::TransferToGM1()
{
	if (gm1 == nullptr || player == nullptr)
	{
		return;
	}

	// ▼急加速終了
	player->isAcceleration = false;
	player->isHeightLimit = true;
	player->inputEnabled = true;
	player->forwardSpeed = 500.0f;

	// ▼転送用Cubeの削除
	for (int i = 0; i < CUBE_MAX; i++)
	{
		if (cubes[i] != nullptr)
		{
			DeleteGO(cubes[i]);
			cubes[i] = nullptr;
		}
	}

	// ▼訓練施設の削除
	for (int i = 0; i < STAGE_MAX; i++)
	{
		if (stages[i] != nullptr)
		{
			DeleteGO(stages[i]);
			stages[i] = nullptr;
		}
	}

	// ▼扉削除
	if (gate != nullptr)
	{
		DeleteGO(gate);
		gate = nullptr;
	}

	// ▼訓練用UI削除
	if (UI != nullptr)
	{
		DeleteGO(UI);
		UI = nullptr;
	}

	// ▼チュートリアル用ドドメキ削除
	if (dodo1 != nullptr)
	{
		DeleteGO(dodo1);
		dodo1 = nullptr;
	}

	// ▼緊急警報音停止
	if (errorSound != nullptr)
	{
		DeleteGO(errorSound);
		errorSound = nullptr;
	}

	// ▼本編開始
	gm1->isWaitingTransfer = false;

	// ▼GM2停止
	isPlaying = false;

	// ▼GM2自身を削除
	DeleteGO(this);
}
