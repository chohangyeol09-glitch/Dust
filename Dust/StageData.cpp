#include "pch.h"
#include "StageData.h"

// [TODO A-5] 2스테이지: Normal+Fast+Heavy, 3스테이지: Splitter 까지 섞기
const vector<StageInfo> STAGES =
{
	{{
		{{{DustType::Normal, 10}}, 5, 15.f},
		{{{DustType::Normal, 15}}, 8, 15.f},
	}},
	{{
		{{{DustType::Normal, 15}}, 8, 20.f},
		{{{DustType::Normal, 20}}, 11, 20.f},
	}},
	{{
		{{{DustType::Normal, 20}}, 11, 20.f},
		{{{DustType::Normal, 25}}, 14, 25.f},
		{{{DustType::Normal, 30}}, 17, 25.f},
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
