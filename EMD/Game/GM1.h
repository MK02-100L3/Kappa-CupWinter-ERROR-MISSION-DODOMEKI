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
class Magazine;
class GM1:public IGameObject 

{
public:
	GM1();
	~GM1();
	bool Start();
	void Update();
	void Render(RenderContext&rc);

	//////////////
	//ポインター//
	/////////////
	SkyCube* sky = nullptr;
	ColliderGM colliderGM;
	Player* player = nullptr;
	PlayerCamera* Camera = nullptr;
	Sight* sight = nullptr;
	PlayerBullet* bullet = nullptr;
	EnemyBullet* Ebullet = nullptr;
	//Stage* stage = nullptr;
	ModelRender modelRender;
	//ポインタ達
	


	/////////////////
	// ▼Stage管理////
	///////////////////

	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;
	Stage* stages[STAGE_MAX] = {};
	//////////////////
	//▼Whitcell管理//
	////////////////////

	bool isWhiteCellSpawn = true;
	float whiteCellSpawnTimer = 0.0f;
	float whiteCellSpawnInterval = 2.0f;
	static constexpr int WHITE_CELL_MAX = 5;
	WhiteCell* whiteCells[WHITE_CELL_MAX] = {};
	bool SpawnWhiteCell();

	////////////////////
	// ▼HelT管理////////
	///////////////////
	static constexpr int HEL_T_MAX = 3;
	static constexpr float HEL_T_START_TIME = 60.0f;
	HelT* helTs[HEL_T_MAX] = {};
	bool isHelTSpawn = false;
	float helTSpawnTimer = 0.0f;
	float helTSpawnInterval = 4.0f;
	bool SpawnHelT();

	//////////////////
	// ▼Cube管理//////
	/////////////////////
	static constexpr int CUBE_MAX = 3;
	static constexpr float CUBE_START_TIME = 180.0f;
	Cube* cubes[CUBE_MAX] = {};
	bool isCubeSpawn = false;
	float cubeSpawnTimer = 0.0f;
	float cubeSpawnInterval = 4.0f;
	bool SpawnCube();
	void UpdateCubes();

	/////////////////////
	// ▼Enemy共通管理
	///////////////
	static constexpr float ENEMY_DELETE_DISTANCE = 600.0f;
	void UpdateSpawnFlags();
	void SpawnEnemies(float deltaTime);
	void UpdateEnemies();
	Vector3 RandomSpawnPosition(bool isCube);



	// ▼後方の削除判定距離

	



	// ▼Enemy管理関数



	HelT* helT = nullptr;






	float Time = 0.0f;

	

	



	static bool isPlaying;



	int score = 0;



	int whiteCellKillCount = 0;

	int helTKillCount = 0;

	// ▼Enemyの初回生成管理

	bool isEnemySpawned = false;



	// ▼スコア表示
	void Finish(bool isClear);

	// ▼チュートリアルからの遷移管理

	bool isTutorialTransfer = false;



	// ▼本編ステージの基準座標

	float mainStageZ = 0.0f;

	// ▼転送終了まで本編を待機

	bool isWaitingTransfer = false;


	///////////////
	//fontRender//
	//////////////
	FontRender ScoreUI;
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;
	FontRender model1;
	FontRender MagazineUI;
};



