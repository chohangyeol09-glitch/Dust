#include "pch.h"
#include "Mop.h"
#include "CircleCollider.h"
#include "Stain.h"
#include "GDISelector.h"

Mop::Mop()
{
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void Mop::Update()
{
	SetPos(Input::GetMousePos());
	m_holding = GET_KEY(Key::LBUTTON);
}

void Mop::Render(HDC hdc)
{
	GDISelector brush(hdc, m_holding ? BrushType::LightGray : BrushType::Hollow);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
}

void Mop::OnCollisionStay(Collider* other)
{
	if (!m_holding)
		return;

	Stain* stain = dynamic_cast<Stain*>(other->GetOwner());
	if (stain == nullptr)
		return;

	stain->Wipe();
}
