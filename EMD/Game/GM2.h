#pragma once
#include "ColliderGM.h"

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
	// ▼チュートリアルの状態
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

	// ▼基本関数
	GM2();
	~GM2();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ▼訓練・スコア
	void SpawnTarget();
	void AddTargetScore();

	TutorialState state = TutorialState::Intro;
	static bool isPlaying;
	float Time = 0.0f;

	static constexpr int FIXED_SCORE = 5;
	static constexpr int CLEAR_SCORE = 10;
	int targetScore = 0;
	bool isMovingTarget = false;
	bool isShootingComplete = false;
	float targetSpawnTimer = 0.0f;
	float targetSpawnInterval = 2.0f;


	// ▼ゲームオブジェクト
	Player* player = nullptr;
	PlayerCamera* Camera = nullptr;
	Sight* sight = nullptr;
	PlayerBullet* bullet = nullptr;
	SkyCube* sky = nullptr;
	Stage* stage = nullptr;
	TutorialUI* UI = nullptr;
	Dodo1* dodo1 = nullptr;
	ControlTower* control = nullptr;

	// ▼Cube・ステージ
	static constexpr int CUBE_MAX = 7;
	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;

	Cube* cubes[CUBE_MAX] = {};
	Stage* stages[STAGE_MAX] = {};
	ColliderGM colliderGM;
	// ▼電脳空間のCube管理
	void SpawnCubes();
	void UpdateCubes();
	Vector3 RandomCubePosition();
	// ▼フォント・UI
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;
	FontRender model1;
	FontRender ScoreUI;


	Gate* gate = nullptr;

	// ▼ステージの再配置
	bool isStageLoop = true;

	// ▼扉の座標
	float gateZ = 0.0f;

	// ▼Playerの停止位置
	float stopZ = 0.0f;
	float stopDistance = 700.0f;
	// ▼管制塔通信終了後の待機
	bool isControlComplete = false;
	float gateWaitTimer = 0.0f;
	float gateWaitTime = 0.5f;
	// ▼扉の生成
	void SpawnGate();
	float transferTimer = 0.0f;
	float transferTime = 3.0f;

	// ▼本編ステージの配置
	float mainStageZ = 0.0f;
	float mainStageDistance = 10000.0f;
	bool isMainStagePrepared = false;

	// ▼転送用Cubeの再配置
	bool isCubeLoop = true;
	// ▼本編ゲームマネージャー
	GM1* gm1 = nullptr;

	// ▼本編への遷移
	void PrepareMainStage();
	void TransferToGM1();
};
