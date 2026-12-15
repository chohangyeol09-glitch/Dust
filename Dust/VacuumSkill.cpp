#include "pch.h"
#include "VacuumSkill.h"
#include "Object.h"
#include "Dust.h"
#include "Rigidbody.h"


void VacuumSkill::Update()
{
	if (m_timer > 0.f)
		m_timer -= fDT;

	if (!m_unlocked)
		return;

	if (GET_KEYDOWN(Key::RBUTTON) && m_timer <= 0.f)
	{
		Activate();
		m_timer = m_cooldown;
	}
}

void VacuumSkill::Activate()
{
	Vec2 center = GetOwner()->GetPos();

	for (Dust* dust : Dust::GetAll())
	{
		if (dust->IsDead() || dust->IsLocked())
			continue;

		Vec2 toCenter = center - dust->GetPos();
		float dist = toCenter.Length();
		if (dist > m_range)
			continue;

		if (Rigidbody* rb = dust->GetComponent<Rigidbody>())
			rb->SetVelocity(toCenter * m_power);
	}
}
