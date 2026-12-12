#pragma once
#include "Scene.h"
class Button;

class StageSelectScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void Scroll(float delta);
	void UpdateButtons();
private:
	struct StageButton
	{
		Button* button;
		float worldX;
	};
	vector<StageButton> m_stageBtns;
	Button* m_leftBtn = nullptr;
	Button* m_rightBtn = nullptr;
	float m_viewX = 0.f;
	float m_targetX = 0.f;
	float m_maxViewX = 0.f;
	int m_pageCount = 1;
};