#pragma once
#include "Object.h"
class Rigidbody;
class Animator;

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
	void Catch();
private:
	void ChangeDirection();
	void SetupAnimation();
	void RunSkill();
	void Split();
private:
	const DustInfo* m_info = nullptr;
	Rigidbody* m_rigidbody = nullptr;
	Vec2  m_moveDir;
	float m_turnTimer = 0.f;
	Animator* m_animator = nullptr;
	float m_skillTimer = 0.f;
	inline static vector<Dust*> s_all;
};