#include "pch.h"
#include "TestBall.h"
#include "CircleCollider.h"
#include "Rigidbody.h"

TestBall::TestBall()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	//m_rb->SetAirDrag(1.5f);//공기저항
	//m_rb->SetBounce(0.6f);//튕기는거
	m_rb->SetMaxVelocity({ 800.f, 800.f });

	AddComponent<CircleCollider>();
}

void TestBall::Render(HDC hdc)
{
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(GRAY_BRUSH));
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);
}

void TestBall::Lock(Vec2 pos)
{
	m_locked = true;
	SetPos(pos);
	m_rb->SetVelocity({0,0});
	m_rb->SetIsKinematic(true);
}

bool TestBall::IsLocked() const
{
	return m_locked;
}
