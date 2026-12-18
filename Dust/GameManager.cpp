#include "pch.h"
#include "GameManager.h"
#include "StageData.h"
#include "UpgradeData.h"
#include "AbilityData.h"
#include <cmath>

const int MONEY_PER_SCORE = 7;
const float UPGRADE_COST_GROWTH = 1.2f;

void GameManager::StartRun(int stageIndex)
{
	ResetRun();
	m_stageIndex = stageIndex;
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
	return StageData::GetStage(m_stageIndex);
}

const RoundInfo* GameManager::GetCurrentRoundInfo() const
{
	const StageInfo* stage = GetCurrentStage();
	if (stage == nullptr || m_roundIndex < 0 || m_roundIndex >= (int)stage->rounds.size())
		return nullptr;
	return &stage->rounds[m_roundIndex];
}

bool GameManager::IsLastRound() const
{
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
	m_runStats[(int)info.stat] += info.value;
	if (info.stat2 != StatType::END)
		m_runStats[(int)info.stat2] += info.value2;
}