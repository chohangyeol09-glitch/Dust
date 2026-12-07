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
	void RunEffect();
	void Split();
private:
	const DustInfo* m_info = nullptr;
	Rigidbody* m_rigidbody = nullptr;
	Animator* m_animator = nullptr;   // created only when a type has a sprite
	bool  m_useSprite = false;        // false -> ellipse with m_info->brush
	Vec2  m_moveDir;
	float m_turnTimer = 0.f;
	float m_effectTimer = 0.f;        // counts down to RunEffect

	inline static vector<Dust*> s_all;
};
