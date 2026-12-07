#include "pch.h"
#include "TestBall.h"
#include "CircleCollider.h"
#include "Rigidbody.h"
#include "DustPan.h"

TestBall::TestBall()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	//m_rb->SetAirDrag(1.5f);//공기저항
	//m_rb->SetBounce(0.6f);//튕기는거
	m_rb->SetMaxVelocity({ 800.f, 800.f });

	m_collider = AddComponent<CircleCollider>();
}

void TestBall::FixedUpdate(float dt)
{
	if (IsLocked())
		KeepInsidePan();
}

void TestBall::Render(HDC hdc)
{
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(GRAY_BRUSH));
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);
}

void TestBall::Lock(DustPan* pan)
{
	m_pan = pan;
	m_rb->SetVelocity({0,0});
	m_collider->SetRadius(10.f);
	SetLayer(Layer::Dust);
	KeepInsidePan();
}

bool TestBall::IsLocked() const
{
	return m_pan != nullptr;
}

void TestBall::KeepInsidePan()
{
	float r = GetSize().x / 2.f;
	Vec2 before = GetPos();
	Vec2 after = m_pan->GetInside(before, r);
	SetPos(after);

	Vec2 vel = m_rb->GetVelocity();
	if (after.x != before.x) vel.x = 0.f;
	if (after.y != before.y) vel.y = 0.f;
	m_rb->SetVelocity(vel);
}
