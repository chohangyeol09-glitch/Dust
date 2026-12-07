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
	// [TODO B-3] GetUpgradeLevel, IsUpgradeUnlocked, IsUpgradeMaxed, CanBuy, TryBuy, GetStat 선언

private:
	int m_stageIndex = -1;
	int m_roundIndex = 0;
	vector<int> m_abilities;
	int m_roundScore = 0;
	int m_money = 0;
	int m_runMoney = 0;
	std::set<int> m_clearedStages;
	// [TODO B-3] vector<int> m_upgradeLevels; 추가 (ResetRun 에서 지우지 않음)
};