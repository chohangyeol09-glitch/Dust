#pragma once
#include "Object.h"
// 강화 씬의 고정 UI 배경: 좌우 여백, 위 바(골드), 아래 패널(호버 노드 정보)
// Layer::UI + ZOrder -1 → 노드 위, 버튼 아래
class UpgradeHud : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetHoveredId(int id) { m_hoveredId = id; }
private:
	void RenderInfo(HDC hdc, Vec2 center, Vec2 size);
private:
	int m_hoveredId = -1;
};
