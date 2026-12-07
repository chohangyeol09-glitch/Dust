#pragma once
#include "Object.h"

//테스트 적
class Rigidbody;
class DustPan;

class TestBall : 
	public Object
{
public:
	TestBall();
	void Render(HDC hdc) override;
	void Lock(DustPan* pan);
	bool IsLocked() const;
private:
	void KeepInsidePan();
private:
	bool m_locked = false;
	Rigidbody* m_rb = nullptr;
	DustPan* m_pan = nullptr;
};
