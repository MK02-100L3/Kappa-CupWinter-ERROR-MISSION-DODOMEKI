#pragma once
#include "ColliderGM.h"
class Player;
class Stage;
class PlayerCamera;
class Sight;
class PlayerBullet;
class Cube;
class ColliderGM;
class TutorialUI;
class Target;
class GM2 :public IGameObject
{
public:
	GM2();
	~GM2();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void SpawnTarget();
	float targetSpawnTimer = 0.0f;
	float targetSpawnInterval = 2.0f;
	bool isMovingTarget = false;
	int targetScore = 0;
	ModelRender modelRender;
	//ポインタ達
	Player* player;
	PlayerCamera* Camera;
	//static constexpr int CUBE_MAX = 1;
	//Cube* cubes;//[CUBE_MAX] = {};
	static constexpr int CUBE_MAX = 3;
	//static constexpr int STAGE_MAX = 4;
	//Stage* stages[STAGE_MAX] = {};
	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;
	Stage* stages[STAGE_MAX] = {};
	SkyCube* sky = nullptr;
	Cube* cubes[CUBE_MAX] = {};
	Sight* sight;
	PlayerBullet* bullet;
	ColliderGM colliderGM;
	Stage* stage;
	TutorialUI* UI = nullptr;
	float Time;
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;
	FontRender model1;
	FontRender ScoreUI;
	void AddTargetScore();

	bool isShootingComplete = false;

	static constexpr int FIXED_SCORE = 10;
	static constexpr int CLEAR_SCORE = 30;
	
	static bool isPlaying;



};

