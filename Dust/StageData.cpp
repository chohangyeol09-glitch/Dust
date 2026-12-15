#include "pch.h"
#include "StageData.h"

const vector<StageInfo> STAGES =
{
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 10}}, 5, 12.f},
		{{{DustType::Normal, 15}}, 8, 15.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 12}, {DustType::Fast, 4}}, 9, 15.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 5}, {DustType::Heavy, 2}}, 14, 20.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 23.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 25.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 23.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 25.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 23.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 25.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 23.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 25.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 23.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 25.f},
	}}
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
