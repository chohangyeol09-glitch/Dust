#include "pch.h"
#include "MousePusher.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "GameManager.h"

MousePusher::MousePusher()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetIsKinematic(true);//부딪히긴한지만 안 밀리게

	m_collider = AddComponent<CircleCollider>();
	m_collider->SetTrigger(true);

	// 강화된 밀기 반경 (기본 12 = 지름 24)
	float radius = GET_SINGLE(GameManager)->GetStat(StatType::PushRadius);
	SetSize({ radius * 2.f, radius * 2.f });
}

void MousePusher::Update()
{
	Vec2 mouse = Input::GetMousePos();

	//float dt = fDT;
	////속도가 있어야 관성이 있어서 밀리더라 근데 이게 어울리는지는 모르겠음
	//m_rb->SetVelocity(dt > 0.f ? (mouse - GetPos()) / dt : Vec2{});
	SetPos(mouse);

	//마우스 버튼 누를때만 트리거 꺼서 밀리게
	m_holding = GET_KEY(Key::LBUTTON);
	m_collider->SetTrigger(!m_holding);
}

void MousePusher::Render(HDC hdc)
{
	// 홀드 중이면 채워서 아니면 테두리만
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc,
		::GetStockObject(m_holding ? DKGRAY_BRUSH : HOLLOW_BRUSH));
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);
}
