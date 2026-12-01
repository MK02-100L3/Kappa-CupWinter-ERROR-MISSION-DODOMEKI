#include "stdafx.h"
#include "Game.h"
#include "GM1.h"
#include "Title.h"

bool Game::Start()
{
	NewGO<Title>(0);
	
	return true;
}

void Game::Update()
{
	// g_renderingEngine->DisableRaytracing();
}

void Game::Render(RenderContext& rc)
{
	
}