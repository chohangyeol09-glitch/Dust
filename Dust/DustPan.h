#pragma once
#include "Object.h"

class Animator;

class DustPan :
	public Object
{
public:
	DustPan();
	void OnCollisionStay(Collider* other) override;
	void Render(HDC hdc) override;
	Vec2 GetInside(Vec2 pos, float radius) const;
private:
	Animator* m_animator = nullptr;
};