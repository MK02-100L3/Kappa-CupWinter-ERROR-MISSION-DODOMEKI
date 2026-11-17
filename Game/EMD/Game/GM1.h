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
	Player* player;
	PlayerCamera* Camera;
	//static constexpr int CUBE_MAX = 1;
	Cube* cubes;//[CUBE_MAX] = {};
	WhiteCell* whiteCell;
	HelT* helT;
	Sight* sight;
	PlayerBullet* bullet;
	EnemyBullet* Ebullet;
	ColliderGM colliderGM;

	float Time;
	FontRender Timer;
	FontRender HP1;
	FontRender HP2;

	FontRender model1;
	FontRender model2;
	FontRender model3;
	FontRender model4;
	FontRender model5;
	//////////////
	FontRender model6;
	FontRender model7;
	//////////////
	FontRender model8;
	FontRender model9;
	//////////
	FontRender model10;
	
	/// //////
	FontRender model11;
	FontRender model12;
	///////////////

	FontRender model13;




};

