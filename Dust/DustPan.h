#pragma once
#include "Object.h"

class Animator;
class Dust;

class DustPan :
	public Object
{
public:
	DustPan();
	void OnCollisionStay(Collider* other) override;
	void Render(HDC hdc) override;
	Vec2 GetInside(Vec2 pos, float radius) const;
private:
	void Update() override;
	void CatchAllDust();
private:
	vector<Dust*> m_dusts;
	float m_timer = 0.f;
	float m_interval = 3.f;
};