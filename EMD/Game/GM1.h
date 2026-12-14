#pragma once
#include "ColliderGM.h"
#include "sound/SoundSource.h"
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

class GM1 : public IGameObject
{
public:
	// ==================================================
	// 基本関数
	// ==================================================
	GM1();
	~GM1();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ==================================================
	// ゲーム進行・Enemy管理関数
	// ==================================================
	void UpdateSpawnFlags();
	Vector3 RandomSpawnPosition(bool isCube);
	void SpawnEnemies(float deltaTime);
	bool SpawnWhiteCell();
	bool SpawnHelT();
	bool SpawnCube();
	void UpdateEnemies();
	void UpdateCubes();
	void Finish(bool isClear);

	// ==================================================
	// ゲームオブジェクト・共通処理
	// ==================================================
	SkyCube* sky = nullptr;
	ColliderGM colliderGM;
	Player* player = nullptr;
	PlayerCamera* Camera = nullptr;
	Sight* sight = nullptr;
	PlayerBullet* bullet = nullptr;
	EnemyBullet* Ebullet = nullptr;
	//Stage* stage = nullptr;
	ModelRender modelRender;
	// ▼本編BGM
	SoundSource* bgm = nullptr;
	// ==================================================
	// Stage管理
	// ==================================================
	static constexpr int STAGE_MAX = 5;
	static constexpr float STAGE_LENGTH = 572.9618f;
	Stage* stages[STAGE_MAX] = {};

	// ==================================================
	// WhiteCell管理
	// ==================================================
	bool isWhiteCellSpawn = true;
	float whiteCellSpawnTimer = 0.0f;
	float whiteCellSpawnInterval = 2.0f;
	static constexpr int WHITE_CELL_MAX = 5;
	WhiteCell* whiteCells[WHITE_CELL_MAX] = {};

	// ==================================================
	// HelT管理
	// ==================================================
	static constexpr int HEL_T_MAX = 3;
	static constexpr float HEL_T_START_TIME = 60.0f;
	HelT* helTs[HEL_T_MAX] = {};
	bool isHelTSpawn = false;
	float helTSpawnTimer = 0.0f;
	float helTSpawnInterval = 4.0f;
	HelT* helT = nullptr;

	// ==================================================
	// Cube管理
	// ==================================================
	static constexpr int CUBE_MAX = 3;
	static constexpr float CUBE_START_TIME = 180.0f;
	Cube* cubes[CUBE_MAX] = {};
	bool isCubeSpawn = false;
	float cubeSpawnTimer = 0.0f;
	float cubeSpawnInterval = 4.0f;

	// ==================================================
	// Enemy共通管理
	// ==================================================
	static constexpr float ENEMY_DELETE_DISTANCE = 600.0f;
	bool isEnemySpawned = false;

	// ==================================================
	// ゲーム進行・スコア
	// ==================================================
	float Time = 0.0f;
	static bool isPlaying;
	int score = 0;
	int whiteCellKillCount = 0;
	int helTKillCount = 0;

	// ==================================================
	// チュートリアルからの遷移
	// ==================================================
	bool isTutorialTransfer = false;
	float mainStageZ = 0.0f;
	bool isWaitingTransfer = false;

	// ==================================================
	// FontRender
	// ==================================================
	FontRender ScoreUI;
	FontRender Timer;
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
