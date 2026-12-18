// AbilityData.cpp  (UTF-8 BOM으로 저장)
#include "pch.h"
#include "AbilityData.h"

const AbilityInfo ABILITIES[] =
{
	{ L"빗자루 범위 +20%",   StatType::BroomRadius,       0.20f },
	{ L"빗자루 힘 +10%",     StatType::BroomPower,        0.10f },
	{ L"쓰레받기 +20%",      StatType::DustPanSize,       0.20f },
	{ L"골드 +30%",          StatType::GoldRate,          0.30f },
	{ L"먼지 점수 +1",       StatType::BonusScore,        1.f },
	{ L"라운드 시간 +5초",   StatType::RoundTime,         5.f },
	{ L"스킬 쿨다운 -15%",   StatType::SkillCooldown,    -0.15f },
	{ L"황금 먼지 확률 +10%", StatType::GoldenChance,     0.10f },
	{ L"쓰레받기 쿨타임 -30%", StatType::DustPanSpeed,   -0.30f },
	{ L"골드 +80% 시간 -5초", StatType::GoldRate,         0.80f, StatType::RoundTime, -5.f },
	{ L"할당량 -15%",        StatType::QuotaRate,        -0.15f },
	{ L"먼지 속도 -30%",     StatType::DustSpeed,        -0.30f },
	{ L"먼지 무게 -30%",     StatType::DustMass,         -0.30f },
	{ L"시간 +8초 골드 -20%", StatType::RoundTime,        8.f, StatType::GoldRate, -0.20f },
};

int AbilityData::GetCount() { return (int)std::size(ABILITIES); }

const AbilityInfo& AbilityData::GetInfo(int id)
{
	if (id < 0 || id >= GetCount())
		id = 0;
	return ABILITIES[id];
}