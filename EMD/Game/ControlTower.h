#pragma once
class ControlTower:public IGameObject
{
public:
	ControlTower();
	~ControlTower();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	SpriteRender Window;

	// ▼ログの進行管理
	int logIndex = 0;
	int charIndex = 0;

	// ▼文字送り
	float charTimer = 0.0f;
	float charInterval = 0.03f;

	// ▼表示状態
	bool isLogComplete = false;

	// ▼表示中の文章
	std::wstring currentLog;
	FontRender titleFont;
	FontRender logFont;
	void LogUpdate();
};

