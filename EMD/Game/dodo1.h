#pragma once

class Dodo1 : public IGameObject
{
public:
	// ▼基本関数
	Dodo1();
	~Dodo1();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ▼メッセージ制御
	bool IsIntroComplete() const
	{
		return isIntroComplete;
	}

	void TrainingMessage(int nextIndex);
	void ShowMessage(const wchar_t* text);
	void HideMessage();

	// ▼メッセージの進行・表示状態
	int messageIndex = 0;
	int trainingMessageIndex = -1;
	bool isMessageVisible = true;
	bool isIntroComplete = false;
	float moveProgress = 0.0f;
	// ▼描画素材
	// ▼表情差分
	static constexpr int EXPRESSION_MAX = 6;
	SpriteRender expressions[EXPRESSION_MAX];
	int expressionIndex = 0;
	void SetExpression(int index);
	SpriteRender window1;
	FontRender nameFont;
	FontRender messageFont;
	void EmergencyMessage(int nextIndex);
	int emergencyMessageIndex = -1;
};
