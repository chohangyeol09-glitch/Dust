#include "pch.h"
#include "StageData.h"

// round = { { {type, count}, ... }, targetValue, timeLimit }
const vector<StageInfo> STAGES =
{
	// stage 1: normal only
	{{
		{{{DustType::Normal, 10}}, 5, 15.f},
		{{{DustType::Normal, 15}}, 8, 15.f},
	}},
	// stage 2: normal + fast + heavy
	{{
		{{{DustType::Normal, 12}, {DustType::Fast, 4}}, 9, 20.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 5}, {DustType::Heavy, 2}}, 14, 20.f},
	}},
	// stage 3: every type, splitter included
	{{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 20.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Splitter, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Splitter, 4}}, 26, 25.f},
	}},
};

int StageData::GetStageCount()
{
	return (int)STAGES.size();
}

const StageInfo* StageData::GetStage(int stageIndex)
{
	if (stageIndex < 0 || stageIndex >= GetStageCount())
		return nullptr;
	return &STAGES[stageIndex];
}
