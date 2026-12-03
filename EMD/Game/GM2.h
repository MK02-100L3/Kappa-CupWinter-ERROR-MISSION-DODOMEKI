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

	static constexpr int FIXED_SCORE = 10;
	static constexpr int CLEAR_SCORE = 30;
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

	// ▼Cube・ステージ
	static constexpr int CUBE_MAX = 3;
	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;

	Cube* cubes[CUBE_MAX] = {};
	Stage* stages[STAGE_MAX] = {};
	ColliderGM colliderGM;

	// ▼フォント・UI
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;
	FontRender model1;
	FontRender ScoreUI;
};
