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

	void SetBaseSize(float addSize) 
	{
		m_size.x += addSize; m_size.y += addSize; RefreshStats();
	}
	void RefreshStats();
private:
	void Update() override;
	void CatchAllDust();
private:
	vector<Dust*> m_dusts;

	Vec2 m_size = { 64.f,64.f };
	float m_timer = 0.f;
	float m_interval = 3.f;
};