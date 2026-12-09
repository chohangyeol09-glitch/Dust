#pragma once
#include "Scene.h"
class UpgradeNode;
class Button;

class UpgradeScene : public Scene
{
public:
	void Init() override;
public:
	Vec2 WorldToScreen(Vec2 world) const { return { world.x - m_viewX, world.y }; }
	bool IsInContent(Vec2 screen) const; 
	const vector<UpgradeNode*>& GetNodes() const { return m_nodes; }
	UpgradeNode* GetNode(int id) const;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void Scroll(float delta);
	UpgradeNode* FindHovered() const;
	void RenderNodeInfo(HDC hdc, int id);
private:
	vector<UpgradeNode*> m_nodes;  
	Button* m_leftBtn = nullptr;
	Button* m_rightBtn = nullptr;
	float m_viewX = 0.f;
	float m_targetX = 0.f;
	float m_maxViewX = 0.f;
};