#pragma once
#include "ColliderGM.h"
#include "sound/SoundSource.h"

class Player;
class Stage;
class PlayerCamera;
class Sight;
class PlayerBullet;
class Cube;
class TutorialUI;
class Dodo1;
class Target;
class GM1;
class Gate;
class ControlTower;

class GM2 : public IGameObject
{
public:
	// ==================================================
	// チュートリアルの状態（型定義）
	// ==================================================
	enum class TutorialState
	{
		Intro,
		Move,
		Aim,
		Fire,
		FixedTarget,
		MovingTarget,
		Complete,
		Error
	};

	// ==================================================
	// 基本関数
	// ==================================================
	GM2();
	~GM2();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ==================================================
	// 訓練・ステージ・遷移管理関数
	// ==================================================
	void SpawnTarget();
	void AddTargetScore();
	void SpawnGate();
	Vector3 RandomCubePosition();
	void SpawnCubes();
	void UpdateCubes();
	void PrepareMainStage();
	void TransferToGM1();

	// ==================================================
	// ゲーム進行
	// ==================================================
	TutorialState state = TutorialState::Intro;
	static bool isPlaying;
	float Time = 0.0f;

	// ==================================================
	// 訓練・スコア
	// ==================================================
	static constexpr int FIXED_SCORE = 5;
	static constexpr int CLEAR_SCORE = 10;
	int targetScore = 0;
	bool isMovingTarget = false;
	bool isShootingComplete = false;
	float targetSpawnTimer = 0.0f;
	float targetSpawnInterval = 2.0f;

	// ==================================================
	// ゲームオブジェクト・共通処理
	// ==================================================
	Player* player = nullptr;
	PlayerCamera* Camera = nullptr;
	Sight* sight = nullptr;
	PlayerBullet* bullet = nullptr;
	SkyCube* sky = nullptr;
	Stage* stage = nullptr;
	TutorialUI* UI = nullptr;
	Dodo1* dodo1 = nullptr;
	ControlTower* control = nullptr;
	Gate* gate = nullptr;
	GM1* gm1 = nullptr;
	ColliderGM colliderGM;

	// ▼音源管理
	SoundSource* bgm = nullptr;
	SoundSource* errorSound = nullptr;

	// ==================================================
	// Stage管理
	// ==================================================
	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;
	Stage* stages[STAGE_MAX] = {};
	bool isStageLoop = true;

	// ==================================================
	// Cube管理
	// ==================================================
	static constexpr int CUBE_MAX = 7;
	Cube* cubes[CUBE_MAX] = {};
	bool isCubeLoop = true;

	// ==================================================
	// 扉・管制塔管理
	// ==================================================
	float gateZ = 0.0f;
	float stopZ = 0.0f;
	float stopDistance = 700.0f;
	bool isControlComplete = false;
	float gateWaitTimer = 0.0f;
	float gateWaitTime = 0.5f;

	// ==================================================
	// 本編への遷移
	// ==================================================
	float transferTimer = 0.0f;
	float transferTime = 3.0f;
	float mainStageZ = 0.0f;
	float mainStageDistance = 10000.0f;
	bool isMainStagePrepared = false;

	// ==================================================
	// FontRender
	// ==================================================
	FontRender Timer;
	FontRender ScoreUI;
	FontRender AmmoUI;
	FontRender MagazineUI;

	// ==================================================
	// SpriteRender
	// ==================================================
	SpriteRender magazine;
	SpriteRender ammo;
	SpriteRender HP;
	SpriteRender HPb;
	SpriteRender TimeBer;
	SpriteRender Score;
};
