#include "pch.h"
#include "UpgradeData.h"

const UpgradeNodeInfo UPGRADE_NODES[] =
{
	//    이름             설명                          열 줄        선행 규칙       가격 최대스탯                         값
	{ L"빗자루 범위",  L"빗자루 범위 +10%",           0, 0, {},      PrereqRule::All,  10, 5, StatType::BroomRadius,       0.10f },
	{ L"빗자루 힘",    L"미는 힘 +10%",               1,-1, {0},     PrereqRule::All,  15, 5, StatType::BroomPower,        0.10f },
	{ L"골드 획득",    L"골드 획득량 +10%",           1, 0, {0},     PrereqRule::All,  20, 5, StatType::GoldRate,          0.10f },
	{ L"쓰레받기 크기", L"쓰레받기 크기 +10%",         1, 1, {0},     PrereqRule::All,  15, 3, StatType::DustPanSize,       0.10f },

	{ L"로봇 청소기",  L"스킬: 로봇 청소기 소환",     2,-1, {1},     PrereqRule::All, 100, 1, StatType::UnlockRobotVacuum, 1.f   },
	{ L"추가 점수",    L"먼지당 점수 +1",             2, 0, {2},     PrereqRule::All,  60, 3, StatType::BonusScore,        1.f   },
	{ L"청소기",       L"스킬: 청소기 소환",          2, 1, {3},     PrereqRule::All, 100, 1, StatType::UnlockVacuum,      1.f   },
	{ L"라운드 시간",  L"라운드 시간 +5초",           2, 2, {3},     PrereqRule::All,  40, 3, StatType::RoundTime,         5.f   },

	{ L"로봇 유지시간", L"로봇 유지 시간 +1초",        3,-1, {4},     PrereqRule::All,  50, 3, StatType::RobotDuration,     1.f   },
	{ L"스킬 쿨다운",  L"모든 스킬 쿨다운 -8%",       3, 0, {4, 6},  PrereqRule::Any,  80, 3, StatType::SkillCooldown,    -0.08f },
	{ L"청소기 범위",  L"청소기 범위 +15%",           3, 1, {6},     PrereqRule::All,  50, 3, StatType::VacuumRadius,      0.15f },
	{ L"자석 쓰레받기", L"쓰레받기가 먼지를 끌어당김",  3, 2, {7},     PrereqRule::All, 150, 1, StatType::MagnetDustPan,     1.f   },

	{ L"로봇 속도",    L"로봇 이동 속도 +15%",        4,-1, {8},     PrereqRule::All,  60, 3, StatType::RobotSpeed,        0.15f },
	{ L"선택지 +1",    L"능력 선택지 +1",             4, 0, {5, 9},  PrereqRule::All, 300, 1, StatType::ChoiceCount,       1.f   },
	{ L"청소기 힘",    L"쓰레받기로 보내는 힘 +15%",  4, 1, {10},    PrereqRule::All,  60, 3, StatType::VacuumPower,       0.15f },
	{ L"자석 범위",    L"자석 범위 +20%",             4, 2, {11},    PrereqRule::All,  80, 3, StatType::MagnetRadius,      0.20f },

	{ L"로봇 크기",    L"로봇 크기 +15%",             5,-1, {12},    PrereqRule::All,  80, 2, StatType::RobotSize,         0.15f },
	{ L"무기 획득",    L"새 무기 해금",               5, 0, {13},    PrereqRule::All, 500, 1, StatType::UnlockWeapon2,     1.f   },
};

int UpgradeData::GetCount()
{
	return (int)std::size(UPGRADE_NODES);
}

const UpgradeNodeInfo& UpgradeData::GetUpgradeInfo(int id)
{
	if (id < 0 || id >= GetCount())
		id = 0;
	return UPGRADE_NODES[id];
}