#pragma once
#include "Object.h"
// 강화 노드 사이 연결선 (선행 → 자식). Layer::BackGround 에 둬서 노드 밑에 그려짐
class UpgradeLinks : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetViewX(float viewX) { m_viewX = viewX; }
private:
	float m_viewX = 0.f;
};
