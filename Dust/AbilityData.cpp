// AbilityData.cpp  (UTF-8 BOM으로 저장)
#include "pch.h"
#include "AbilityData.h"

const AbilityInfo ABILITIES[] =
{
	{ L"빗자루 범위 +20%",   StatType::BroomRadius,       0.20f },
	{ L"빗자루 힘 +20%",     StatType::BroomPower,        0.20f },
	{ L"쓰레받기 +20%",      StatType::DustPanSize,       0.20f },
	{ L"골드 +30%",          StatType::GoldRate,          0.30f },
	{ L"먼지 점수 +1",       StatType::BonusScore,        1.f },
	{ L"라운드 시간 +5초",   StatType::RoundTime,         5.f },
	{ L"스킬 쿨다운 -15%",   StatType::SkillCooldown,    -0.15f },
};

int AbilityData::GetCount() { return (int)std::size(ABILITIES); }

const AbilityInfo& AbilityData::GetAbilityInfo(int id)
{
	if (id < 0 || id >= GetCount())
		id = 0;
	return ABILITIES[id];
}