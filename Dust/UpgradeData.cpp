#include "pch.h"
#include "UpgradeData.h"

const UpgradeNodeInfo UPGRADE_NODES[] =
{
	/* 0*/ { L"빗자루 범위 I", L"빗자루 범위 +5%", 0, 0, {}, 25, 5, StatType::BroomRadius, 0.05f },

	/* 1*/ { L"빗자루 힘 I", L"미는 힘 +5%", 1, -1, {0}, 40, 5, StatType::BroomPower, 0.05f },
	/* 2*/ { L"골드 획득 I", L"골드 획득량 +5%", 1, 0, {0}, 50, 5, StatType::GoldRate, 0.05f },
	/* 3*/ { L"쓰레받기 크기 I", L"쓰레받기 크기 +12%", 1, 1, {0}, 40, 3, StatType::DustPanSize, 0.12f },

	/* 4*/ { L"로봇 청소기", L"스킬: 로봇 청소기 소환", 2, -1, {1}, 500, 1, StatType::UnlockRobotVacuum, 1.f },
	/* 5*/ { L"황금 먼지 I", L"골드 10배 황금 먼지 확률 +1%", 2, 0, {2}, 100, 5, StatType::GoldenChance, 0.01f },
	/* 6*/ { L"청소기", L"스킬: 청소기 소환", 2, 1, {3}, 500, 1, StatType::UnlockVacuum, 1.f },
	/* 7*/ { L"라운드 시간 I", L"라운드 시간 +2초", 2, 2, {3}, 100, 4, StatType::RoundTime, 2.f },

	/* 8*/ { L"로봇 유지시간 I", L"로봇 유지 시간 +0.25초", 3, -1, {4}, 125, 3, StatType::RobotDuration, 0.25f },
	/* 9*/ { L"골드 획득 II", L"골드 획득량 +5%", 3, 0, {5}, 250, 5, StatType::GoldRate, 0.05f },
	/*10*/ { L"청소기 범위 I", L"청소기 범위 +11%", 3, 1, {6}, 125, 3, StatType::VacuumRadius, 0.111f },
	/*11*/ { L"쓰레받기 속도", L"쓰레받기 이동 쿨다운 -8%", 3, 2, {7}, 150, 5, StatType::DustPanSpeed, -0.08f },

	/*12*/ { L"로봇 속도 I", L"로봇 이동 속도 +4%", 4, -1, {8}, 150, 3, StatType::RobotSpeed, 0.04f },
	/*13*/ { L"추가 점수", L"먼지당 점수 +1", 4, 0, {9}, 400, 3, StatType::BonusScore, 1.f },
	/*14*/ { L"청소기 힘 I", L"당기는 힘 +11%", 4, 1, {10}, 150, 3, StatType::VacuumPower, 0.111f },
	/*15*/ { L"자석 쓰레받기", L"쓰레받기가 먼지를 끌어당김", 4, 2, {11}, 750, 1, StatType::MagnetDustPan, 1.f },

	/*16*/ { L"로봇 속도 II", L"로봇 이동 속도 +4%", 5, -1, {12}, 400, 3, StatType::RobotSpeed, 0.04f },
	/*17*/ { L"스킬 쿨다운 I", L"모든 스킬 쿨다운 -3%", 5, 0, {12, 13, 14}, 200, 4, StatType::SkillCooldown, -0.03f },
	/*18*/ { L"빗자루 범위 II", L"빗자루 범위 +5%", 5, 1, {14}, 200, 5, StatType::BroomRadius, 0.05f },
	/*19*/ { L"자석 범위 I", L"자석 범위 +10%", 5, 2, {15}, 200, 3, StatType::MagnetRadius, 0.10f },

	/*20*/ { L"로봇 크기", L"로봇 크기 +4%", 6, -1, {16}, 300, 4, StatType::RobotSize, 0.04f },
	/*21*/ { L"무기 획득", L"새 무기 해금", 6, 0, {17}, 2500, 1, StatType::UnlockWeapon2, 1.f },
	/*22*/ { L"빗자루 힘 II", L"미는 힘 +5%", 6, 1, {18}, 200, 5, StatType::BroomPower, 0.05f },
	/*23*/ { L"라운드 시간 II", L"라운드 시간 +2초", 6, 2, {19}, 350, 4, StatType::RoundTime, 2.f },

	/*24*/ { L"로봇 유지시간 II", L"로봇 유지 시간 +0.25초", 7, -1, {20}, 350, 3, StatType::RobotDuration, 0.25f },
	/*25*/ { L"스킬 쿨다운 II", L"모든 스킬 쿨다운 -3%", 7, 0, {21}, 500, 4, StatType::SkillCooldown, -0.03f },
	/*26*/ { L"청소기 범위 II", L"청소기 범위 +11%", 7, 1, {22}, 350, 3, StatType::VacuumRadius, 0.111f },
	/*27*/ { L"자석 범위 II", L"자석 범위 +10%", 7, 2, {23}, 500, 3, StatType::MagnetRadius, 0.10f },

	/*28*/ { L"로봇 추가", L"로봇 소환 수 +1", 8, -1, {24}, 800, 1, StatType::RobotCount, 1.f },
	/*29*/ { L"황금 먼지 II", L"골드 10배 황금 먼지 확률 +1%", 8, 0, {25}, 500, 5, StatType::GoldenChance, 0.01f },
	/*30*/ { L"청소기 힘 II", L"당기는 힘 +11%", 8, 1, {26}, 350, 3, StatType::VacuumPower, 0.111f },

	/*31*/ { L"선택지 +1", L"능력 선택지 +1", 9, 0, {29}, 1500, 1, StatType::ChoiceCount, 1.f },
	/*32*/ { L"쓰레받기 크기 II", L"쓰레받기 크기 +12%", 9, 1, {30}, 250, 3, StatType::DustPanSize, 0.12f },

	/*33*/ { L"골드 획득 III", L"골드 획득량 +5%", 10, 0, {31}, 600, 5, StatType::GoldRate, 0.05f },

	/*34*/ { L"모으기 빗자루", L"빗자루가 먼지를 밀지 않고 끌어모음", 0, -1, {0}, 1000, 1, StatType::BroomGather, 1.f },
};

int UpgradeData::GetCount()
{
	return (int)std::size(UPGRADE_NODES);
}

const UpgradeNodeInfo& UpgradeData::GetInfo(int id)
{
	if (id < 0 || id >= GetCount())
		id = 0;
	return UPGRADE_NODES[id];
}