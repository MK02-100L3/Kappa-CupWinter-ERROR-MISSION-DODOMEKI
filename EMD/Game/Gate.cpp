#include "stdafx.h"
#include "Gate.h"
Gate::Gate()
{
	position1 = Vector3(0.0f, 0.0f, 5000.0f);
	position2 = Vector3(0.0f, 0.0f, 5000.0f);
	model1.Init("Assets/modelData/Stage/gate1_Fixed.tkm");
	model2.Init("Assets/modelData/Stage/gate2_Fixed.tkm");

	model1.SetPosition(position1);
	model2.SetPosition(position2);

	model1.Update();
	model2.Update();

}
Gate::~Gate()
{

}
bool Gate::Start()
{
	return true;
}
void Gate::Update()
{
    Open();

    model1.SetPosition(position1);
    model2.SetPosition(position2);

    model1.Update();
    model2.Update();
}
void Gate::Open()
{
    if (!isOpen || isOpenComplete)
    {
        return;
    }

    float step =
        openSpeed * g_gameTime->GetFrameDeltaTime();

    float remaining = openDistance - moved;

    if (step > remaining)
    {
        step = remaining;
    }

    position1.x -= step;
    position2.x += step;

    moved += step;

    if (moved >= openDistance)
    {
        isOpenComplete = true;
    }
}
void Gate::Render(RenderContext& rc)
{
	model1.Draw(rc);
	model2.Draw(rc);

}
