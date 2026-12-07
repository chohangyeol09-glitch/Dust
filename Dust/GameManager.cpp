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
		return 0;
	return m_upgradeLevels[id];
}

bool GameManager::IsUpgradeUnlocked(int id) const
{
	const UpgradeNodeInfo* node = UpgradeData::GetNode(id);
	if (node == nullptr)
		return false;
	for (int prereq : node->prereqs)
	{
		if (GetUpgradeLevel(prereq) < 1)
			return false;
	}
	return true;
}

bool GameManager::IsUpgradeMaxed(int id) const
{
	const UpgradeNodeInfo* node = UpgradeData::GetNode(id);
	return node != nullptr && GetUpgradeLevel(id) >= node->maxLevel;
}

bool GameManager::CanBuy(int id) const
{
	const UpgradeNodeInfo* node = UpgradeData::GetNode(id);
	if (node == nullptr)
		return false;
	return IsUpgradeUnlocked(id) && !IsUpgradeMaxed(id) && m_money >= node->cost;
}

bool GameManager::TryBuy(int id)
{
	if (!CanBuy(id))
		return false;
	if ((int)m_upgradeLevels.size() < UpgradeData::GetNodeCount())
		m_upgradeLevels.resize(UpgradeData::GetNodeCount(), 0);
	m_money -= UpgradeData::GetNode(id)->cost;   // run money (result screen) untouched
	++m_upgradeLevels[id];
	return true;
}

float GameManager::GetStat(StatType stat) const
{
	float value = UpgradeData::GetBaseStat(stat);
	int count = std::min((int)m_upgradeLevels.size(), UpgradeData::GetNodeCount());
	for (int id = 0; id < count; ++id)
	{
		const UpgradeNodeInfo* node = UpgradeData::GetNode(id);
		if (node->stat == stat)
			value += node->valuePerLevel * m_upgradeLevels[id];
	}
	return UpgradeData::ClampStat(stat, value);
}
