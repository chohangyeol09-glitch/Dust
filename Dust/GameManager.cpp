#include "pch.h"
#include "GameManager.h"
#include "StageData.h"
#include "UpgradeData.h"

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
	{
		return 0;	
	}
	return m_upgradeLevels[id];
}

bool GameManager::IsUpgradeUnlocked(int id) const
{
	const UpgradeNodeInfo& node = UpgradeData::GetUpgradeInfo(id);
	if (node.prereqs.empty())
		return true;

	bool any = false;
	bool all = true;
	for (int pre : node.prereqs)
	{
		bool preUpgraded = GetUpgradeLevel(pre) >= 1;
		any = any || preUpgraded;
		all = all && preUpgraded;
	}
	return node.rule == PrereqRule::All ? all : any;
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

	if ((int)m_upgradeLevels.size() < UpgradeData::GetCount())
		m_upgradeLevels.resize(UpgradeData::GetCount(), 0);
}

float GameManager::GetStat(StatType stat) const
{
	float sum = 0.f;
	int count = std::min((int)m_upgradeLevels.size(), UpgradeData::GetCount());
	for (int i = 0; i < count; ++i)
	{
		const UpgradeNodeInfo& node = UpgradeData::GetUpgradeInfo(i);
		if (node.stat == stat)
			sum += node.valuePerLevel * m_upgradeLevels[i];
	}
	return sum;
}