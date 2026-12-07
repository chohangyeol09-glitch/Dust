#pragma once
#include "Object.h"

//테스트 적
class Rigidbody;
class DustPan;
class CircleCollider;

class TestBall : 
	public Object
{
public:
	TestBall();
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;
	void Lock(DustPan* pan);
	bool IsLocked() const;
private:
	void KeepInsidePan();
private:
	Rigidbody* m_rb = nullptr;
	CircleCollider* m_collider = nullptr;
	DustPan* m_pan = nullptr;
};
