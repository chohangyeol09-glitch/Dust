#pragma once
#include "Object.h"

class Animator;
class Dust;
class BoxCollider;

class DustPan :
	public Object
{
public:
	DustPan();
	void OnCollisionStay(Collider* other) override;
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;
	Vec2 GetInside(Vec2 pos, float radius) const;

	void AddBaseSize(float addSize) 
	{
		m_size.x += addSize; m_size.y += addSize; RefreshStats();
	}
	void RefreshStats();
	float GetMoveRatio() const { return m_moveTimer / m_moveInterval; }
private:
	void Update() override;
	void CatchAllDust();
	//손잡이를 뺀 몸통 영역
	Vec2 GetBodyCenter() const;
	Vec2 GetBodySize() const;
	void UpdateCollider();

	void PullDust();
private:
	vector<Dust*> m_dusts;
	BoxCollider* m_collider = nullptr;

	Vec2 m_size = { 64.f,64.f };
	float m_catchTimer = 0.f;
	float m_catchInterval = 3.f;

	float m_moveTimer = 0.f;
	float m_moveInterval = 5.f;

	bool m_magnet = false;
	float m_magnetRadius = 0.f;
};