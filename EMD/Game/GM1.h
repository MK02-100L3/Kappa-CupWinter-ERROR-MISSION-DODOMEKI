#pragma once
#include "ColliderGM.h"
class Player;
class PlayerCamera;
class Cube;
class WhiteCell;
class HelT;
class Sight;
class PlayerBullet;
class EnemyBullet;
class Stage;
class GM1:public IGameObject 
{
public:
	GM1();
	~GM1();

	bool Start();
	void Update();
	void Render(RenderContext&rc);


	ModelRender modelRender;
	//ポインタ達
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
	ColliderGM colliderGM;

	Player* player = nullptr;
	PlayerCamera* Camera = nullptr;
	WhiteCell* whiteCell = nullptr;
	HelT* helT = nullptr;
	Sight* sight = nullptr;
	PlayerBullet* bullet = nullptr;
	EnemyBullet* Ebullet = nullptr;
	Stage* stage = nullptr;


	float Time;
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;

	FontRender model1;
	

	static bool isPlaying;

	int score = 0;

	int whiteCellKillCount = 0;
	int helTKillCount = 0;

	void Finish(bool isClear);
	// ▼チュートリアルからの遷移管理
	bool isTutorialTransfer = false;

	// ▼本編ステージの基準座標
	float mainStageZ = 0.0f;
	// ▼転送終了まで本編を待機
	bool isWaitingTransfer = false;
};

