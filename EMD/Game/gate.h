#pragma once
class Gate:public IGameObject
{
public:
	Gate();
	~Gate();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	ModelRender model1;
	ModelRender model2;
	Vector3 position1;
	Vector3 position2;
	void Open();

	bool isOpen = false;
	bool isOpenComplete = false;

	float openSpeed = 200.0f;
	float openDistance = 800.0f;
	float moved = 0.0f;

};

