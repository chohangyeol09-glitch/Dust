#pragma once
#include "Button.h"
// 강화 트리의 노드 하나. 월드 좌표를 들고 있고, 씬이 매 프레임 (월드 - viewX) 로 SetPos 함
class UpgradeNode : public Button
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetNodeId(int id);
	int  GetNodeId() const { return m_id; }
	Vec2 GetWorldPos() const { return m_worldPos; }
	bool IsHovered() const;               // 노드 영역 안 + 마우스 오버
	static bool IsMouseInTreeArea();      // 좌우 화살표 여백 / 위아래 바 제외
private:
	int  m_id = -1;
	Vec2 m_worldPos;
};
