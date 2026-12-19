#pragma once
namespace StageData
{
	int GetStageCount();
	const StageInfo* GetStage(int stageIndex);

	const StageInfo* GetEndlessStage();
	RoundInfo MakeEndlessRound(int roundIndex);
	float GetEndlessScale(int roundIndex);
}