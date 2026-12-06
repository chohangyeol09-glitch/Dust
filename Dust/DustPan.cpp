#include "pch.h"
#include "DustPan.h"
#include "BoxCollider.h"
#include "TestBall.h"
#include "Collider.h"

DustPan::DustPan()
{
	AddComponent<BoxCollider>()->SetTrigger(true);
}

void DustPan::OnCollisionStay(Collider* other)
{
	TestBall* ball = dynamic_cast<TestBall*>(other->GetOwner());
	if (ball == nullptr)
		return;

	Vec2 diff = ball->GetPos() - GetPos();
	Vec2 half = GetSize() / 2;
	if (std::fabs(diff.x) < half.x && std::fabs(diff.y) < half.y)
	{
		if (!ball->IsLocked())
			ball->Lock(GetPos());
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