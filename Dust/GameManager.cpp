#include "pch.h"
#include "GameManager.h"
#include "StageData.h"
#include "UpgradeData.h"
#include "AbilityData.h"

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
	if (stageIndex < 0 || stageIndex >= StageData::GetStageCount())
		return false;
	return stageIndex == 0 || IsStageCleared(stageIndex - 1);
}

int GameManager::GetUpgradeLevel(int id) const
{
	if (id < 0 || id >= (int)m_upgradeLevels.size())
		return 0;
	return m_upgradeLevels[id];
}

bool GameManager::IsUpgradeUnlocked(int id) const
{
	for (int i : UpgradeData::GetUpgradeInfo(id).prereqs)
		if (GetUpgradeLevel(i) < 1)
			return false;
	return true;
}

bool GameManager::IsUpgradeMaxed(int id) const
{
	return GetUpgradeLevel(id) >= UpgradeData::GetUpgradeInfo(id).maxLevel;
}

bool GameManager::CanBuy(int id) const
{
	return IsUpgradeUnlocked(id) && !IsUpgradeMaxed(id) && m_money >= UpgradeData::GetUpgradeInfo(id).cost;
}

bool GameManager::TryBuy(int id)
{
	if (id < 0 || id >= UpgradeData::GetCount() || !CanBuy(id))
		return false;

	m_money -= UpgradeData::GetUpgradeInfo(id).cost;
	++m_upgradeLevels[id];
	return true;
}

float GameManager::GetStat(StatType stat) const
{
	float sum = m_runStats[(int)stat];
	for (int i = 0; i < UpgradeData::GetCount(); ++i)
	{
		const UpgradeNodeInfo& node = UpgradeData::GetUpgradeInfo(i);
		if (node.stat == stat)
			sum += node.valuePerLevel * m_upgradeLevels[i];
	}
	return sum;
}

void GameManager::EarnMoney(int baseAmount)
{
	float total = baseAmount * (1.f + GetStat(StatType::GoldRate)) + m_moneyCarry;
	int whole = (int)total;
	m_moneyCarry = total - whole;
	AddMoney(whole);
}

void GameManager::AddAbility(int abilityId)
{
	m_abilities.push_back(abilityId);
	const AbilityInfo& info = AbilityData::GetAbilityInfo(abilityId);
	m_runStats[(int)info.stat] += info.value;
}