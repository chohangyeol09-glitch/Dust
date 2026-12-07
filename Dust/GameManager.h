#pragma once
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
	void NextRound() { ++m_roundIndex; }

	void AddAbility(int abilityId) { m_abilities.push_back(abilityId); }
	const vector<int>& GetAbilities() const { return m_abilities; }

	void ResetRoundScore() { m_roundScore = 0; }
	void AddScore(int score);
	int  GetRoundScore() const { return m_roundScore; }
	void AddMoney(int amount);
	int  GetMoney() const { return m_money; }
	int GetRunMoney() const { return m_runMoney; }

	void MarkStageCleared(int stageIndex) { m_clearedStages.insert(stageIndex); }
	bool IsStageCleared(int stageIndex) const { return m_clearedStages.contains(stageIndex); }
	bool IsStageUnlocked(int stageIndex) const;   

	// permanent upgrades (not reset by ResetRun)
	int  GetUpgradeLevel(int id) const;
	bool IsUpgradeUnlocked(int id) const;   // ALL prereqs level >= 1
	bool IsUpgradeMaxed(int id) const;
	bool CanBuy(int id) const;              // unlocked, < maxLevel, enough money
	bool TryBuy(int id);                    // spend money, ++level
	float GetStat(StatType stat) const;     // base + sum(level * valuePerLevel)

private:
	int m_stageIndex = -1;
	int m_roundIndex = 0;
	vector<int> m_abilities;
	int m_roundScore = 0;
	int m_money = 0;
	int m_runMoney = 0;
	std::set<int> m_clearedStages;
	vector<int> m_upgradeLevels;            // index = UpgradeData node id
};