#include "pch.h"
#include "VacuumSkill.h"
#include "Object.h"
#include "Dust.h"
#include "Rigidbody.h"
#include "Effect.h"

void VacuumSkill::Update()
{
	if (m_timer > 0.f)
		m_timer -= fDT;

	if (!m_unlocked || Time::GetScale() <= 0.f)
		return;

	if (GET_KEYDOWN(Key::E) && m_timer <= 0.f)
	{
		Activate();
		m_timer = m_cooldown;
	}
}

void VacuumSkill::Activate()
{
	Vec2 center = GetOwner()->GetPos();
	Effect::Spawn(EffectType::Vacuum, center, 
		{ m_range * 2, m_range * 2 });

	for (Dust* dust : Dust::GetAll())
	{
		if (dust->IsDead() || dust->IsLocked() || dust->IsTrapped())
			continue;

		Vec2 toCenter = center - dust->GetPos();
		float dist = toCenter.Length();
		if (dist > m_range)
			continue;

		if (Rigidbody* rb = dust->GetComponent<Rigidbody>())
			rb->SetVelocity(toCenter * (m_power / std::sqrt(rb->GetMass())));
	}
}
