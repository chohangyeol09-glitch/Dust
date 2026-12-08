#include "pch.h"
#include "MousePusher.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "Animator.h"

MousePusher::MousePusher()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetIsKinematic(true);//부딪히긴한지만 안 밀리게

	m_collider = AddComponent<CircleCollider>();
	m_collider->SetTrigger(true);

	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"BroomStick_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 1, 0.1f, true);
	m_animator->AddAnimation(L"Sweep", L"BroomStick_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 2, 0.4f, true)
		->SetEndEvent([this]() { m_animator->Play(L"Idle"); });

	m_animator->Play(L"Idle");
}

void MousePusher::Update()
{
	Vec2 mouse = Input::GetMousePos();

	float dt = fDT;
	m_rb->SetVelocity(dt > 0.f 
		? (mouse - GetPos()).Normalized() * m_pushPower/ dt 
		: Vec2{});
	//속도가 있어야 관성이 있어서 밀리더라 근데 이게 어울리는지는 모르겠음
	SetPos(mouse);

	//마우스 버튼 누를때만 트리거 꺼서 밀리게
	m_holding = GET_KEY(Key::LBUTTON);
	m_collider->SetTrigger(!m_holding);
}

void MousePusher::Render(HDC hdc)
{
	if (GET_KEY(Key::LBUTTON))
		m_animator->Play(L"Sweep");
	else
		m_animator->Play(L"Idle");
}
