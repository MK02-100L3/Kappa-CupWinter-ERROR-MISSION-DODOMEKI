#include "stdafx.h"
#include "Title.h"
#include "PlayerSprite.h"
#include "WhiteCellSprite.h"
#include "HelTSprite.h"
#include "GM2.h"
#include "sound/SoundSource.h"
bool Title::Start()
{
    title.Init("Assets/Sprite/Title.dds", 2560, 1440);
    title.SetScale(Vector3(0.8f, 0.8f, 0.8f));
    title.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
    // ▼タイトルBGM
    g_soundEngine->ResistWaveFileBank(0, "Assets/sound/Title.wav");

    bgm = NewGO<SoundSource>(0);
    bgm->Init(0);
    bgm->Play(true);
   // bgm->Play(true);

    player = NewGO<PlayerSprite>(0);

    for (int i = 0; i < WhiteCellCount; i++)
    {
        whiteCell[i] = NewGO<WhiteCellSprite>(0);
        whiteCell[i]->player = player;
    }
    whiteCell[0]->FollowOffset =Vector3(-130.0f, 100.0f, 0.0f);

    whiteCell[1]->FollowOffset =Vector3(130.0f, 100.0f, 0.0f);

    whiteCell[2]->FollowOffset =Vector3(0.0f, -150.0f, 0.0f);
    whiteCell[0]->FollowSpeed = 280.0f;
    whiteCell[1]->FollowSpeed = 320.0f;
    whiteCell[2]->FollowSpeed = 360.0f;

    helT = NewGO<HelTSprite>(0);
    helT->player = player;
    // ▼開始案内
    startText.SetPosition({0.0f, -400.0f, 0.0f});
    startText.SetColor(g_vec4White);
    startText.SetText(L"PRESS A BUTTON");
    startText.SetPivot(0.5f, 0.5f);
    title.Update();

    return true;
}
void Title::Update()
{
    if (g_pad[0]->IsTrigger(enButtonA))
    {
        // ▼タイトルBGMを終了
        if (bgm != nullptr)
        {
            DeleteGO(bgm);
            bgm = nullptr;
        }

        // ▼タイトル専用白血球を削除
        for (int i = 0; i < WhiteCellCount; i++)
        {
            if (whiteCell[i] != nullptr)
            {
                DeleteGO(whiteCell[i]);
                whiteCell[i] = nullptr;
            }
        }

        // ▼タイトル専用ヘルTを削除
        if (helT != nullptr)
        {
            DeleteGO(helT);
            helT = nullptr;
        }

        // ▼タイトル専用Playerを削除
        if (player != nullptr)
        {
            DeleteGO(player);
            player = nullptr;
        }

        // ▼チュートリアル開始
        NewGO<GM2>(0);

        // ▼タイトル自身を削除
        DeleteGO(this);
        return;
    }
}
void Title::Render(RenderContext& rc)
{
    // ====================
    // 奥側の機体を描画
    // ====================

    if (player != nullptr && player->IsBack())
    {
        player->DrawSprite(rc);
    }

    for (int i = 0; i < WhiteCellCount; i++)
    {
        if (whiteCell[i] != nullptr && whiteCell[i]->IsBack())
        {
            whiteCell[i]->DrawSprite(rc);
        }
    }

    if (helT != nullptr && helT->IsBack())
    {
        helT->DrawSprite(rc);
    }

    // ====================
    // タイトルロゴ
    // ====================

    title.Draw(rc);

    // ====================
    // 手前側の機体を描画
    // ====================

    if (player != nullptr && !player->IsBack())
    {
        player->DrawSprite(rc);
    }

    for (int i = 0; i < WhiteCellCount; i++)
    {
        if (whiteCell[i] != nullptr && !whiteCell[i]->IsBack())
        {
            whiteCell[i]->DrawSprite(rc);
        }
    }

    if (helT != nullptr && !helT->IsBack())
    {
        helT->DrawSprite(rc);
        // ▼開始案内
        startText.Draw(rc);
    }
}