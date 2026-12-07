#pragma once
#include "Object.h"
class Rigidbody;
// [TODO A-4] class Animator; 전방선언 추가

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
	// [TODO A-4] SetupAnimation(), RunEffect(), Split() 선언 추가
private:
	const DustInfo* m_info = nullptr;
	Rigidbody* m_rigidbody = nullptr;
	Vec2  m_moveDir;
	float m_turnTimer = 0.f;
	// [TODO A-4] m_animator, m_useSprite, m_effectTimer 멤버 추가

	inline static vector<Dust*> s_all;
};