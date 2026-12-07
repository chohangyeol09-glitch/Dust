#include "pch.h"
#include "UpgradeData.h"

// id = 배열 인덱스. prereqs 는 앞쪽 id 를 가리키게 (왼쪽 → 오른쪽)
const vector<UpgradeNodeInfo> UPGRADE_NODES =
{
	//  이름              열 행  선행        비용 최대  스탯                         레벨당
	{ L"넓은 손",          0,  0, {},          5,  3, StatType::PushRadius,       3.f   }, // 0
	{ L"여유 시간",        1, -1, {0},         8,  3, StatType::RoundTime,        2.f   }, // 1
	{ L"알뜰 청소",        1,  1, {0},        10,  3, StatType::MoneyMultiplier,  0.1f  }, // 2
	{ L"끈끈이 바닥",      2, -1, {1},        15,  3, StatType::DustSpeed,       -0.05f }, // 3
	{ L"더 넓은 손",       2,  0, {1, 2},     20,  3, StatType::PushRadius,       4.f   }, // 4
	{ L"수금 전문가",      2,  1, {2},        18,  3, StatType::MoneyMultiplier,  0.15f }, // 5
	{ L"시간 연장",        3, -1, {3},        30,  2, StatType::RoundTime,        3.f   }, // 6
	{ L"거대한 손",        3,  0, {4},        40,  2, StatType::PushRadius,       6.f   }, // 7
	{ L"둔화 장치",        4, -1, {6},        45,  2, StatType::DustSpeed,       -0.08f }, // 8
	{ L"황금 빗자루",      4,  1, {5},        50,  2, StatType::MoneyMultiplier,  0.25f }, // 9
	{ L"마스터 청소부",    5,  0, {7, 8, 9}, 100,  1, StatType::MoneyMultiplier,  0.5f  }, // 10
};

int UpgradeData::GetNodeCount()
{
	return (int)UPGRADE_NODES.size();
}

const UpgradeNodeInfo* UpgradeData::GetNode(int id)
{
	if (id < 0 || id >= GetNodeCount())
		return nullptr;
	return &UPGRADE_NODES[id];
}

Vec2 UpgradeData::GetNodeWorldPos(int id)
{
	const UpgradeNodeInfo* node = GetNode(id);
	if (node == nullptr)
		return {};
	return { LEFT_MARGIN + node->column * COL_GAP, WINDOW_HEIGHT / 2.f + node->row * ROW_GAP };
}

float UpgradeData::GetContentRight()
{
	float right = 0.f;
	for (int id = 0; id < GetNodeCount(); ++id)
		right = std::max(right, GetNodeWorldPos(id).x + NODE_W / 2.f);
	return right;
}

float UpgradeData::GetBaseStat(StatType stat)
{
	switch (stat)
	{
	case StatType::PushRadius:      return 12.f;  // MousePusher 기본 지름 24
	case StatType::RoundTime:       return 0.f;   // 추가 초
	case StatType::MoneyMultiplier: return 1.f;
	case StatType::DustSpeed:       return 1.f;
	default:                        return 0.f;
	}
}

float UpgradeData::ClampStat(StatType stat, float value)
{
	switch (stat)
	{
	case StatType::DustSpeed:       return std::max(value, 0.3f);  // 너무 멈추지 않게
	case StatType::MoneyMultiplier: return std::max(value, 0.f);
	case StatType::PushRadius:      return std::max(value, 1.f);
	case StatType::RoundTime:       return std::max(value, 0.f);
	default:                        return value;
	}
}

wstring UpgradeData::GetStatText(StatType stat, float value)
{
	switch (stat)
	{
	case StatType::PushRadius:      return std::format(L"밀기 반경 +{:g}", value);
	case StatType::RoundTime:       return std::format(L"라운드 시간 +{:g}초", value);
	case StatType::MoneyMultiplier: return std::format(L"골드 획득 +{:g}%", std::round(value * 100.f));
	case StatType::DustSpeed:       return std::format(L"먼지 속도 -{:g}%", std::round(-value * 100.f));
	default:                        return L"";
	}
}
