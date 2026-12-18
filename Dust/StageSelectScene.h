#pragma once
#include "Scene.h"
class Button;
class Sprite;

class StageSelectScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void MoveFocus(int delta);
	void UpdateButtons();
	static float FocusToViewX(int index);
private:
	vector<Button*> m_stageBtns;
	vector<Sprite*> m_doors;
	Button* m_leftBtn = nullptr;
	Button* m_rightBtn = nullptr;
	int   m_focus = 0;        
	float m_viewX = 0.f;
	float m_targetX = 0.f;
};