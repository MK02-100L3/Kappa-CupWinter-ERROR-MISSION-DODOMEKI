#pragma once
class Player;
class PlayerCamera:public IGameObject 
{
public:
	PlayerCamera();
	~PlayerCamera();
	void Update();
	void TPSCamera();
	void FPSCamera();
	void Render(RenderContext& rc);

	Player* player = nullptr;
	// カメラと注視点の距離
	float cameraDistance = 800.0f;

	// カメラの高さ
	float cameraHeight = 50.0f;
	float  radius=400.0f;
	Vector3 target;
	Vector3 position;
	Vector3 CameraPos;
};

