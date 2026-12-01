#include "stdafx.h"
#include "PlayerCamera.h"
#include "Player.h"
#include "GM1.h"
#include "GM2.h"
PlayerCamera::PlayerCamera()
{

}
PlayerCamera::~PlayerCamera()
{
}
void PlayerCamera::Update()
{
	if (!GM1::isPlaying && !GM2::isPlaying)
	{
		return;
	}
	if (player == nullptr)
	{
		player = FindGO<Player>("player");
	}

	if (player == nullptr)
	{
		return;
	}
	position = player->position;
	TPSCamera();
	//FPSCmera();←いずれ使う用

}
void PlayerCamera::TPSCamera()
{
	
	// ① Playerと注視点のX・Y座標差
	float dx = position.x - target.x;
	float dy = position.y - target.y;

	// ② X・Y平面上の距離
	float d = sqrtf(dx * dx + dy * dy);
	
	// ③ Playerが円の外に出た場合
	if (d > radius)
	{
		float excess = d - radius;

		// 超過分だけ注視点を動かす
		target.x += (dx / d) * excess;
		target.y += (dy / d) * excess;
	}
	// ④ Z軸は常にPlayerへ追従
	target.z = position.z;

	// ⑤ カメラ本体の位置
	CameraPos.x = target.x;
	CameraPos.y = target.y + cameraHeight;
	CameraPos.z = position.z - cameraDistance;

	// ⑥ カメラへ反映
	g_camera3D->SetPosition(CameraPos);
	g_camera3D->SetTarget(target);

}
void PlayerCamera:: Render(RenderContext& rc)
{

}