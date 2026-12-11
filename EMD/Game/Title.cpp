#include "stdafx.h"
#include "Title.h"
#include "Explanation.h"
#include "GM2.h"

bool Title::Start()
{
    

    title.Init("Assets/Sprite/Title.dds", 1280, 720);
    title.SetScale(Vector3(8.0f, 8.0f, 5.0f));
    title.SetPosition(Vector3(0.0f, 50.0f, 0.0f));
    return true;
}

void Title::Update()
{
    if (g_pad[0]->IsTrigger(enButtonA))
    {
        NewGO<GM2>(0);
        DeleteGO(this);
        return;
    }

}

void Title::Render(RenderContext& rc)
{
   
    title.Draw(rc);
}
