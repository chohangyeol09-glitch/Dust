#pragma once
#include "Component.h"

class VacuumSkill
	: public Component
{
public:
	void Update() override;
public:
	void SetUnlocked(bool unlocked) { m_unlocked = unlocked; }
	bool IsUnlocked() const { return m_unlocked; }
	float GetCooldownRatio() const { return m_timer / m_cooldown; }
	void SetRange(float range) { m_range = range; }
	void SetPower(float power) { m_power = power; }
	void SetCooldown(float cooldown) { m_cooldown = cooldown; }
private:
	void Activate();
private:
	bool  m_unlocked = false;
	float m_cooldown = 5.f;
	float m_timer = 0.f;
	float m_range = 120.f;
	float m_power = 6.f;
};

