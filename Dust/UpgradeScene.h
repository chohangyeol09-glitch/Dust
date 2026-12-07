#pragma once
#include "Scene.h"
class Button;
class UpgradeNode;
class UpgradeLinks;
class UpgradeHud;

// 영구 강화 트리 씬. 노드는 왼쪽 → 오른쪽으로 화면 밖까지 이어지고 ◀ ▶ 로 화면을 이동
class UpgradeScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRelease() override;
private:
	void CreateNodes();
	void CreateFixedUI();
	void Scroll(float amount);
	float GetMaxView() const;
	void UpdateView();
	void UpdateHover();
private:
	vector<UpgradeNode*> m_nodes;
	UpgradeLinks* m_links = nullptr;
	UpgradeHud* m_hud = nullptr;
	Button* m_leftButton = nullptr;
	Button* m_rightButton = nullptr;
	float m_viewX = 0.f;     // 지금 보이는 위치 (월드 x 오프셋)
	float m_targetX = 0.f;   // 가려는 위치 (스무딩)
};
