#pragma once
#include "Object.h"

//테스트 적
class Rigidbody;
class TestBall : 
	public Object
{
public:
	TestBall();
	void Render(HDC hdc) override;
	void Lock(Vec2 pos);
	bool IsLocked() const;
private:
	bool m_locked = false;
	Rigidbody* m_rb = nullptr;
};
