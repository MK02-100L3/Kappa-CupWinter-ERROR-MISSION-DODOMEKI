#include "stdafx.h"
#include "Game.h"
#include "GM1.h"

bool Game::Start()
{
	NewGO<GM1>(0);
	
	return true;
}

void Game::Update()
{
	// g_renderingEngine->DisableRaytracing();
}

void Game::Render(RenderContext& rc)
{
	
}