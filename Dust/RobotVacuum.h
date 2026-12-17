#pragma once
#include "Object.h"
class Wall;

class RobotVacuum : public Object
{
public:
	RobotVacuum();
	~RobotVacuum() override;
public:
	void Update() override;
	void Render(HDC hdc) override;
	void OnCollisionEnter(Collider* other) override;

	static RobotVacuum* Spawn(Vec2 pos, Vec2 dir);
	static void DestroyAll();
private:
	void Bounce(Wall* wall);
private:
	Vec2  m_dir;
	float m_speed = 0.f;
	float m_timeLeft = 0.f;
	inline static vector<RobotVacuum*> s_all;
};