#include "pch.h"
#include "GameManager.h"
#include "StageData.h"
#include "UpgradeData.h"
#include "AbilityData.h"
#include <cmath>

const int MONEY_PER_SCORE = 7;
const float UPGRADE_COST_GROWTH = 1.2f;
constexpr float LIMIT_EPSILON = 0.001f;

struct RunStatLimit
{
	StatType stat;
	float min;
	float max;
};

constexpr RunStatLimit RUN_STAT_LIMITS[] =
{
	{ StatType::QuotaRate,     -0.45f, 0.f },
	{ StatType::GoldenChance,   0.f,   0.30f },
	{ StatType::RoundTime,    -20.f,  20.f },
	{ StatType::BonusScore,     0.f,   3.f },
	{ StatType::SkillCooldown, -0.6f,  0.f },
	{ StatType::DustPanSpeed,  -0.6f,  0.f },
	{ StatType::DustSpeed,     -0.6f,  0.f },
	{ StatType::DustMass,      -0.6f,  0.f },
};

static const RunStatLimit* FindLimit(StatType stat)
{
	for (const RunStatLimit& limit : RUN_STAT_LIMITS)
		if (limit.stat == stat)
			return &limit;
	return nullptr;
}

void GameManager::StartRun(int stageIndex)
{
	ResetRun();
	m_stageIndex = stageIndex;
	if (IsEndless())
		m_endlessRound = StageData::MakeEndlessRound(m_roundIndex);
}

void GameManager::NextRound()
{
	++m_roundIndex;
	if (IsEndless())
		m_endlessRound = StageData::MakeEndlessRound(m_roundIndex);
}

bool GameManager::IsEndlessUnlocked() const
{
	return IsStageCleared(StageData::GetStageCount() - 1);
}

float GameManager::GetWorldScale() const
{
	return IsEndless() ? StageData::GetEndlessScale(m_roundIndex) : 1.f;
}

void GameManager::ResetRun()
{
	m_stageIndex = -1;
	m_roundIndex = 0;
	m_abilities.clear();
	m_runMoney = 0;
	m_moneyCarry = 0.f;
	std::fill(std::begin(m_runStats), std::end(m_runStats), 0.f);
}

int GameManager::GetRoundCount() const
{
	const StageInfo* stage = GetCurrentStage();
	return (stage != nullptr) ? (int)stage->rounds.size() : 0;
}

const StageInfo* GameManager::GetCurrentStage() const
{
	if (IsEndless())
		return StageData::GetEndlessStage();
	return StageData::GetStage(m_stageIndex);
}

const RoundInfo* GameManager::GetCurrentRoundInfo() const
{
	if (IsEndless())
		return &m_endlessRound;
	const StageInfo* stage = GetCurrentStage();
	if (stage == nullptr || m_roundIndex < 0 || m_roundIndex >= (int)stage->rounds.size())
		return nullptr;
	return &stage->rounds[m_roundIndex];
}

bool GameManager::IsLastRound() const
{
	if (IsEndless())
		return false;
	return m_roundIndex >= GetRoundCount() - 1;
}

void GameManager::AddScore(int score)
{
	m_roundScore += score;
}

void GameManager::AddMoney(int amount)
{
	m_money += amount;
	m_runMoney += amount;
}

bool GameManager::IsStageUnlocked(int stageIndex) const
{
	return stageIndex == 0 || IsStageCleared(stageIndex - 1);
}

int GameManager::GetUpgradeLevel(int id) const
{
	return m_upgradeLevels[id];
}

bool GameManager::IsUpgradeUnlocked(int id) const
{
	for (int i : UpgradeData::GetInfo(id).prereqs)
		if (GetUpgradeLevel(i) < 1)
			return false;
	return true;
}

bool GameManager::IsUpgradeMaxed(int id) const
{
	return GetUpgradeLevel(id) >= UpgradeData::GetInfo(id).maxLevel;
}

int GameManager::GetUpgradeCost(int id) const
{
	float cost = UpgradeData::GetInfo(id).cost * std::pow(UPGRADE_COST_GROWTH, (float)GetUpgradeLevel(id));
	return (int)(cost / 5.f + 0.5f) * 5;
}

bool GameManager::CanBuy(int id) const
{
	return IsUpgradeUnlocked(id) && !IsUpgradeMaxed(id) && m_money >= GetUpgradeCost(id);
}

bool GameManager::TryBuy(int id)
{
	if (!CanBuy(id))
		return false;

	m_money -= GetUpgradeCost(id);
	++m_upgradeLevels[id];
	return true;
}

float GameManager::GetStat(StatType stat) const
{
	float sum = m_runStats[(int)stat];
	for (int i = 0; i < UpgradeData::GetCount(); ++i)
	{
		const UpgradeNodeInfo& node = UpgradeData::GetInfo(i);
		if (node.stat == stat)
			sum += node.valuePerLevel * m_upgradeLevels[i];
	}
	return sum;
}

void GameManager::EarnMoney(int score)
{
	const StageInfo* stage = GetCurrentStage();
	float stageRate = (stage != nullptr) ? stage->moneyRate : 1.f;
	float total = score * MONEY_PER_SCORE * stageRate * (1.f + GetStat(StatType::GoldRate)) + m_moneyCarry;
	int whole = (int)total;
	m_moneyCarry = total - whole;
	AddMoney(whole);
}

void GameManager::AddAbility(int abilityId)
{
	m_abilities.push_back(abilityId);
	const AbilityInfo& info = AbilityData::GetInfo(abilityId);
	AddRunStat(info.stat, info.value);
	if (info.stat2 != StatType::END)
		AddRunStat(info.stat2, info.value2);
}

void GameManager::AddRunStat(StatType stat, float value)
{
	float& current = m_runStats[(int)stat];
	current += value;
	if (const RunStatLimit* limit = FindLimit(stat))
		current = std::clamp(current, limit->min, limit->max);
}

bool GameManager::IsAbilityMaxed(int abilityId) const
{
	auto isMaxed = [this](StatType stat, float value)
		{
			const RunStatLimit* limit = FindLimit(stat);
			if (limit == nullptr)
				return false;
			float current = m_runStats[(int)stat];
			return value > 0.f ? current >= limit->max - LIMIT_EPSILON : current <= limit->min + LIMIT_EPSILON;
		};
	const AbilityInfo& info = AbilityData::GetInfo(abilityId);
	return isMaxed(info.stat, info.value)
		|| (info.stat2 != StatType::END && isMaxed(info.stat2, info.value2));
}