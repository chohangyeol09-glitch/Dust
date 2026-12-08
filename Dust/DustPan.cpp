#include "pch.h"
#include "DustPan.h"
#include "BoxCollider.h"
#include "TestBall.h"
#include "Collider.h"
#include "GameManager.h"
#include "Animator.h"

DustPan::DustPan()
{
	AddComponent<BoxCollider>()->SetTrigger(true);
	m_animator = AddComponent<Animator>();

}

void DustPan::OnCollisionStay(Collider* other)
{
	TestBall* dust = dynamic_cast<TestBall*>(other->GetOwner());
	if (dust == nullptr)
		return;

	Vec2 diff = dust->GetPos() - GetPos();
	Vec2 half = GetSize() / 2;
	if (std::abs(diff.x) < half.x && std::abs(diff.y) < half.y)
	{
		if (!dust->IsLocked())
		{
			dust->Lock(this);
			GET_SINGLE(GameManager)->AddScore(dust->GetPoint());
		}
	}
	else
		return;
}
void DustPan::Render(HDC hdc)
{
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(LTGRAY_BRUSH));
	Utils::DrawRect(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);
}

Vec2 DustPan::GetInside(Vec2 pos, float radius) const
{
	Vec2 center = GetPos();
	Vec2 half = GetSize() / 2.f;

	float innerX = std::max(half.x - radius, 0.f);
	float innerY = std::max(half.y - radius, 0.f);

	return Vec2{
		std::clamp(pos.x, center.x - innerX, center.x + innerX),
		std::clamp(pos.y, center.y - innerY, center.y + innerY)
	};
}
