#include "pch.h"
#include "Mop.h"
#include "CircleCollider.h"
#include "Stain.h"
#include "Animator.h"

Mop::Mop()
{
	AddComponent<CircleCollider>()->SetTrigger(true);

	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"WetBroom_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 1, 0.1f, true);
	m_animator->AddAnimation(L"Wipe", L"WetBroom_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 2, 0.4f, true);

	m_animator->Play(L"Idle");
}

void Mop::Update()
{
	SetPos(Input::GetMousePos());
	m_holding = GET_KEY(Key::LBUTTON);

	m_animator->Play(m_holding ? L"Wipe" : L"Idle");
}

void Mop::Render(HDC hdc)
{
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
