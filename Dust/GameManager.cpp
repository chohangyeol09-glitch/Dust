#include "pch.h"
#include "GameManager.h"
#include "StageData.h"
// [TODO B-3] #include "UpgradeData.h" 추가, 파일 끝에 강화 함수 구현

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