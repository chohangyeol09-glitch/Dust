#pragma once
#include "UpgradeData.h"
class GameManager
{
	DECLARE_SINGLE(GameManager);
public:
	void StartRun(int stageIndex);
	void ResetRun();

	int GetStageIndex() const { return m_stageIndex; }
	int GetRoundIndex() const { return m_roundIndex; }
	int GetRoundCount() const;
	const StageInfo* GetCurrentStage() const;
	const RoundInfo* GetCurrentRoundInfo() const;
	bool IsLastRound() const;
	void NextRound();

	static constexpr int ENDLESS_STAGE_INDEX = -2;
	bool IsEndless() const { return m_stageIndex == ENDLESS_STAGE_INDEX; }
	bool IsEndlessUnlocked() const;
	float GetWorldScale() const;
	void RecordEndless() { m_endlessBest = std::max(m_endlessBest, m_roundIndex + 1); }
	int GetEndlessBest() const { return m_endlessBest; }

	void AddAbility(int abilityId);
	bool IsAbilityMaxed(int abilityId) const;
	const vector<int>& GetAbilities() const { return m_abilities; }

	void ResetRoundScore() { m_roundScore = 0; }
	void AddScore(int score);
	int  GetRoundScore() const { return m_roundScore; }
	void AddMoney(int amount);
	int  GetMoney() const { return m_money; }
	void EarnMoney(int score);
	int GetRunMoney() const { return m_runMoney; }

	void MarkStageCleared(int stageIndex) { m_clearedStages.insert(stageIndex); }
	bool IsStageCleared(int stageIndex) const { return m_clearedStages.contains(stageIndex); }
	bool IsStageUnlocked(int stageIndex) const;   

	int GetUpgradeLevel(int id) const;
	bool IsUpgradeUnlocked(int id) const;
	bool IsUpgradeMaxed(int id) const;
	int GetUpgradeCost(int id) const;
	bool CanBuy(int id) const;
	bool TryBuy(int id);
	float GetStat(StatType stat) const;
	bool HasUpgrade(StatType stat) const { return GetStat(stat) > 0.f; }
private:
	void AddRunStat(StatType stat, float value);
private:
	int m_stageIndex = -1;
	int m_roundIndex = 0;
	RoundInfo m_endlessRound = {};
	int m_endlessBest = 0;
	vector<int> m_abilities;
	int m_roundScore = 0;
	int m_money = 0;
	int m_runMoney = 0;
	float m_moneyCarry = 0.f;
	std::set<int> m_clearedStages;
	vector<int> m_upgradeLevels = vector<int>(UpgradeData::GetCount());
	float m_runStats[(int)StatType::END] = {};
};