#pragma once
#include "Object.h"
class Rigidbody;
class Animator;
class DustPan;
class CircleCollider;
class Stain;

class Dust : public Object
{
public:
	Dust();
	~Dust() override;
public:
	void Update() override;
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

	static Dust* Spawn(DustType type, Vec2 pos);
	static int GetAliveCount();
	static const vector<Dust*>& GetAll() { return s_all; }

	void Setup(DustType type);
	int Catch();
	int GetBaseScore() const { return m_info->score; }

	void Lock(DustPan* pan);
	bool IsLocked() const { return m_pan != nullptr; }

	void Trap(Stain* stain);
	void Release();
	bool IsTrapped() const { return m_stain != nullptr; }
	bool CanBeTrapped() const;
private:
	void ChangeDirection();
	void SetupAnimation();
	void RunSkill();
	void Split();
	void LeaveStain();
	void KeepInsidePan();
private:
	const DustInfo* m_info = nullptr;
	Rigidbody* m_rigidbody = nullptr;
	Vec2  m_moveDir;
	float m_turnTimer = 0.f;
	float m_speed = 0.f;
	float m_scale = 1.f;
	Animator* m_animator = nullptr;
	float m_skillTimer = 0.f;
	inline static vector<Dust*> s_all;

	DustPan* m_pan = nullptr;
	CircleCollider* m_collider = nullptr;
	Stain* m_stain = nullptr;
};