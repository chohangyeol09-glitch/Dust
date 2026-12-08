#pragma once
#include "Object.h"

//테스트 적
class Rigidbody;
class DustPan;
class CircleCollider;

enum class Grade {
	Common = 10,
	Rare = 20,
	Epic = 30,
	Legend = 40
};

class TestBall : 
	public Object
{
public:
	TestBall();
	~TestBall();
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;
	
	void SetGrade(Grade Grade) { m_point = (int)Grade; }
	int GetPoint() const { return m_point; }

	void Lock(DustPan* pan);
	bool IsLocked() const { return m_pan != nullptr; }
private:
	void KeepInsidePan();
private:
	Rigidbody* m_rb = nullptr;
	CircleCollider* m_collider = nullptr;
	DustPan* m_pan = nullptr;

	int m_point = 0;
};
