#pragma once
#include "Object.h"

class DustPan :
	public Object
{
public:
	DustPan();
	void OnCollisionStay(Collider* other) override;
	void Render(HDC hdc) override;
public:
	Vec2 GetInside(Vec2 pos, float radius) const;
};