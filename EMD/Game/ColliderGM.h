#pragma once
enum colliderTag
{
	ID_Player=1,
	ID_PBullet = 2,
	ID_Cube=5,
	ID_WhiteCell = 6,
	ID_HelT = 8,
	ID_EBullet = 10,
	ID_Stage = 11,
	ID_Target=12
};


class Player;
class Cube;
class WhiteCell;
class HelT;
class EnemyBullet;
class PlayerBullet;
class Target;
class ColliderGM:public IGameObject
{
public:
	ColliderGM(){}
	~ColliderGM(){}
	void PlayerCube(Player* player, Cube* cube);
	static bool CheckPlayerCube(Player* player);
	void CubeWhiteCell(Cube* cube, WhiteCell* whiteCell);
	static bool CheckWhiteCellCube(WhiteCell* whiteCell);
	static bool CheckWhiteCellPlayer(WhiteCell* whiteCell);
	void CubeHelT(Cube* cube, HelT* helT);
	static bool CheckHelTCube(HelT* helT);
	static bool CheckEnemyBulletPlayer(EnemyBullet* bullet);
	static WhiteCell* CheckPlayerBulletWhiteCell(PlayerBullet* bullet);
	static HelT* CheckPlayerBulletHelT(PlayerBullet* bullet);
	static bool CheckPlayerStage(Player* player);
	static bool CheckCubeStage(Cube* cube);
	static Target* CheckPlayerBulletTarget(PlayerBullet* bullet);
};

