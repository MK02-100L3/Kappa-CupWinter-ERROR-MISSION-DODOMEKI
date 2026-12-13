#include "stdafx.h"
#include "Dodo1.h"
namespace
{
	Vector3 CHRA_POSITION = Vector3(0.0f, 75.0f, 0.0f);
	Vector3 WINDOW_POSITION = Vector3(0.0f, -400.0f, 0.0f);
	Vector3 NAME_POSITION = Vector3(-480.0f, -280.0f, 0.0f);

	// ▼訓練時の座標
	Vector3 TRAINING_POSITION =Vector3(-750.0f, -400.0f, 0.0f);

	// ▼移動演出にかかる時間（秒）
	constexpr float MOVE_TIME = 2.0f;
	Vector3 MESSAGE_POSITION = Vector3(-540.0f, -370.0f, 0.0f);

	const wchar_t* const MESSAGES[] =
	{
		L"Hello, Master!",
		L"I'm DODOMEKI, your combat support AI.",
		L"I will support you during your missions.",
		L"Now, let's begin your training!",

	};
	constexpr int MESSAGE_MAX = sizeof(MESSAGES) / sizeof(MESSAGES[0]);

	const wchar_t* const TRAINING_MESSAGES[] =
	{
		L"Use the left stick to move.",          // 0
		L"Use the right stick to aim.",          // 1
		L"Press LB or RB to fire.",              // 2
		L"Nice shot! Destroy the targets!",      // 3
		L"Now, try hitting moving targets!",    // 4
		L"Well done, Master! This concludes your--" // 5
	};
	constexpr int TRAINING_MESSAGE_MAX =sizeof(TRAINING_MESSAGES) / sizeof(TRAINING_MESSAGES[0]);
	const wchar_t* const EMERGENCY_MESSAGES[] =
	{
		L"...What?",                          // 0
		L"Wait! Training has only just ended!", // 1
		L"What about Master's safety?!",      // 2
		L"Master! We've lost control!",       // 3
		L"Wait! I'm not finished--!",         // 4
		L"MASTER!!"                          // 5
	};

	constexpr int EMERGENCY_MESSAGE_MAX =sizeof(EMERGENCY_MESSAGES) /sizeof(EMERGENCY_MESSAGES[0]);

	// ▼DDSの並びと表情IDを対応させる
	enum Expression
	{
		Normal, Joy, Angry, Sad, Fun, Surprise
	};

	const char* const EXPRESSION_PATHS[] =
	{
		"Assets/Sprite/chra1.dds",
		"Assets/Sprite/chra2.dds",
		"Assets/Sprite/chra3.dds",
		"Assets/Sprite/chra4.dds",
		"Assets/Sprite/chra5.dds",
		"Assets/Sprite/chra6.dds"
	};

	constexpr int INTRO_EXPRESSIONS[] =
	{
		Fun, Normal, Normal, Fun
	};

	constexpr int TRAINING_EXPRESSIONS[] =
	{
		Normal, Normal, Normal, Joy, Fun, Joy
	};

	constexpr int EMERGENCY_EXPRESSIONS[] =
	{
		Surprise, Angry, Angry, Sad, Angry, Surprise
	};

	static_assert(sizeof(INTRO_EXPRESSIONS) / sizeof(INTRO_EXPRESSIONS[0]) == MESSAGE_MAX, "Intro expression count mismatch");
	static_assert(sizeof(TRAINING_EXPRESSIONS) / sizeof(TRAINING_EXPRESSIONS[0]) == TRAINING_MESSAGE_MAX, "Training expression count mismatch");
	static_assert(sizeof(EMERGENCY_EXPRESSIONS) / sizeof(EMERGENCY_EXPRESSIONS[0]) == EMERGENCY_MESSAGE_MAX, "Emergency expression count mismatch");
}
Dodo1::Dodo1()
{

}
Dodo1::~Dodo1()
{

}
bool Dodo1::Start()
{
	// ▼全表情を初回に読み込む
	static_assert(sizeof(EXPRESSION_PATHS) / sizeof(EXPRESSION_PATHS[0]) == EXPRESSION_MAX, "Expression path count mismatch");
	for (int i = 0; i < EXPRESSION_MAX; i++)
	{
		expressions[i].Init(EXPRESSION_PATHS[i], 512, 512);
		expressions[i].SetPosition(CHRA_POSITION);
		expressions[i].SetScale(Vector3(1.5f, 1.5f, 1.5f));
		expressions[i].Update();
	}

	window1.Init("Assets/Sprite/Windw1.dds", 1792, 512);
	window1.SetPosition(WINDOW_POSITION);
	window1.SetScale(Vector3(0.7f, 0.7f, 0.7f));

	// ▼名前欄
	nameFont.SetPosition(NAME_POSITION);
	nameFont.SetColor(g_vec4White);
	nameFont.SetText(L"DODOMEKI");

	// ▼メッセージの初期状態
	messageIndex = 0;
	trainingMessageIndex = -1;
	emergencyMessageIndex = -1;
	moveProgress = 0.0f;
	isMessageVisible = true;
	isIntroComplete = false;

	// ▼メッセージ欄
	messageFont.SetPosition(MESSAGE_POSITION);
	messageFont.SetColor(g_vec4White);
	messageFont.SetText(MESSAGES[messageIndex]);
	SetExpression(INTRO_EXPRESSIONS[messageIndex]);
	return true;

}
// ▼現在描画する表情を変更
void Dodo1::SetExpression(int index)
{
	if (index < 0 || index >= EXPRESSION_MAX)
	{
		return;
	}
	expressionIndex = index;
}

void Dodo1::TrainingMessage(int nextIndex)
{
	// ▼配列の範囲外防止
	if (nextIndex < 0 ||
		nextIndex >= TRAINING_MESSAGE_MAX)
	{
		return;
	}

	// ▼同じメッセージなら変更しない
	if (trainingMessageIndex == nextIndex)
	{
		return;
	}

	trainingMessageIndex = nextIndex;

	messageFont.SetText(
		TRAINING_MESSAGES[trainingMessageIndex]);
	SetExpression(TRAINING_EXPRESSIONS[trainingMessageIndex]);

	isMessageVisible = true;
}
void Dodo1::EmergencyMessage(int nextIndex)
{
	// ▼配列の範囲外防止
	if (nextIndex < 0 ||
		nextIndex >= EMERGENCY_MESSAGE_MAX)
	{
		return;
	}

	// ▼同じコメントなら変更しない
	if (emergencyMessageIndex == nextIndex)
	{
		return;
	}

	emergencyMessageIndex = nextIndex;

	messageFont.SetText(
		EMERGENCY_MESSAGES[emergencyMessageIndex]);
	SetExpression(EMERGENCY_EXPRESSIONS[emergencyMessageIndex]);

	isMessageVisible = true;
}
void Dodo1::Update()
{
	if (!isMessageVisible)
	{
		return;
	}

	// ▼自己紹介中のみAボタンによるメッセージ送り
	if (!isIntroComplete && g_pad[0]->IsTrigger(enButtonA))
	{
		messageIndex++;

		if (messageIndex >= MESSAGE_MAX)
		{
			isIntroComplete = true;
			// 表示を維持したまま訓練メッセージへ移行
			return;
		}

		messageFont.SetText(MESSAGES[messageIndex]);
		SetExpression(INTRO_EXPRESSIONS[messageIndex]);
	}
	// ▼訓練開始時のキャラクター移動
	if (trainingMessageIndex >= 0 &&
		moveProgress < 1.0f)
	{
		moveProgress +=
			g_gameTime->GetFrameDeltaTime() / MOVE_TIME;

		if (moveProgress > 1.0f)
		{
			moveProgress = 1.0f;
		}

		// ▼滑らかな移動（SmoothStep）
		float t = moveProgress * moveProgress *(3.0f - 2.0f * moveProgress);

		// ▼座標の補間
		Vector3 pos = CHRA_POSITION +(TRAINING_POSITION - CHRA_POSITION) * t;

		// ▼既存の縮小率を維持
		float scale = 1.0f - 0.25f * t;

		// ▼表情が変わっても座標・サイズを維持
		for (int i = 0; i < EXPRESSION_MAX; i++)
		{
			expressions[i].SetPosition(pos);
			expressions[i].SetScale(Vector3(scale, scale, 1.0f));
			expressions[i].Update();
		}
	}
	expressions[expressionIndex].Update();
	window1.Update();
}
void Dodo1::Render(RenderContext& rc)
{
	if (!isMessageVisible)
	{
		return;
	}

	// ▼選択中の表情だけ描画
	expressions[expressionIndex].Draw(rc);
	window1.Draw(rc);

	nameFont.Draw(rc);
	messageFont.Draw(rc);
}