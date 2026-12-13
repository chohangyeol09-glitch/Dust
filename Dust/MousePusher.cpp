#include "pch.h"
#include "MousePusher.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "Animator.h"
#include "Dust.h"
#include "VacuumSkill.h"

MousePusher::MousePusher()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetIsKinematic(true);//부딪히긴한지만 안 밀리게

	m_collider = AddComponent<CircleCollider>();
	m_collider->SetTrigger(true);

	m_vacuumSkill = AddComponent<VacuumSkill>();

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
	if(GET_KEYDOWN(Key::F2))
		SetMode(m_mode == BroomMode::Push ? BroomMode::Dribble : BroomMode::Push);
	if (GET_KEYDOWN(Key::F3))
	{
		cout << "야르렁";
		m_vacuumSkill->SetUnlocked(!m_vacuumSkill->IsUnlocked());
	}

	Vec2 mouse = Input::GetMousePos();
	Vec2 move = mouse - GetPos();
	if (move.LengthSquared() > 1.f)
	{
		Vec2 newDir = move.Normalized();
		m_dir = (m_dir + (newDir - m_dir) * 0.2f).Normalized();
	}

	//마우스 버튼 누를때만 트리거 꺼서 밀리게
	SetPos(mouse);
	m_holding = GET_KEY(Key::LBUTTON);

	if (m_mode == BroomMode::Push)
		m_collider->SetTrigger(!m_holding);
}

void MousePusher::Render(HDC hdc)
{
	if (GET_KEY(Key::LBUTTON))
		m_animator->Play(L"Sweep");
	else
		m_animator->Play(L"Idle");
}

void MousePusher::OnCollisionStay(Collider* other)
{
	if (m_mode != BroomMode::Dribble || !m_holding)
		return;

	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr || dust->IsLocked())
		return;

	Rigidbody* rb = dust->GetComponent<Rigidbody>();
	if (rb == nullptr)
		return;

	Vec2 toBroom = GetPos() - dust->GetPos();
	Vec2 vel = rb->GetVelocity();

	Vec2 accel = toBroom * m_pullPower - vel * m_damping;
	rb->AddForce(accel);
}

void MousePusher::SetMode(BroomMode mode)
{
	m_mode = mode;
	if (m_mode == BroomMode::Push)
	{
		m_collider->SetRadius(0.f);
		m_collider->SetTrigger(true);
	}
	else
	{
		m_collider->SetRadius(40.f);
		m_collider->SetTrigger(true);
	}
}
