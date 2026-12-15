#pragma once
#include "Object.h"
class Rigidbody;
class CircleCollider;
class Animator;
class VacuumSkill;

enum class BroomMode { Push, Dribble };

//마우스 따라다니는 테스트용 충돌 원
class MousePusher : 
	public Object
{
public:
	MousePusher();
	void Update() override;
	void Render(HDC hdc) override;
	void OnCollisionStay(Collider* other) override;
	void SetMode(BroomMode mode);
	void RefreshStats();


private:
	Rigidbody* m_rb = nullptr;
	CircleCollider* m_collider = nullptr;
	Animator* m_animator = nullptr;
	bool m_holding = false;
	Vec2 m_dir = { 1.f, 0.f };
	BroomMode m_mode = BroomMode::Push;

	float m_pushRadius = 16.f;
	float m_dribbleRadius = 40.f;
	float m_pushPower = 0.3f;
	float m_pullPower = 80.f;//클수록 먼지가 잘 따라옴
	float m_damping = 10.f;//클수록 느리게 따라옴

	VacuumSkill* m_vacuumSkill = nullptr;

	float m_dustFxTimer = 0.f;
};
