#include "pch.h"
#include "StageData.h"

const vector<StageInfo> STAGES =
{
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 10}}, 5, 18.f},
		{{{DustType::Normal, 15}}, 8, 20.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 12}, {DustType::Fast, 4}}, 9, 20.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 5}, {DustType::Heavy, 2}}, 14, 25.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 4}, {DustType::Heavy, 2}}, 15, 28.f},
		{{{DustType::Normal, 12}, {DustType::Heavy, 3}, {DustType::Split, 3}}, 20, 30.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 26, 30.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 6}, {DustType::Heavy, 3}}, 20, 29.f},
		{{{DustType::Normal, 14}, {DustType::Heavy, 4}, {DustType::Split, 4}}, 25, 31.f},
		{{{DustType::Normal, 14}, {DustType::Fast, 7}, {DustType::Heavy, 4}, {DustType::Split, 4}}, 31, 32.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 16}, {DustType::Fast, 7}, {DustType::Heavy, 4}}, 26, 30.f},
		{{{DustType::Normal, 15}, {DustType::Fast, 4}, {DustType::Heavy, 5}, {DustType::Split, 5}}, 33, 32.f},
		{{{DustType::Normal, 15}, {DustType::Fast, 8}, {DustType::Heavy, 5}, {DustType::Split, 6}}, 38, 33.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 17}, {DustType::Fast, 9}, {DustType::Heavy, 5}}, 31, 31.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 5}, {DustType::Heavy, 6}, {DustType::Split, 6}}, 39, 33.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 10}, {DustType::Heavy, 6}, {DustType::Split, 7}}, 45, 34.f},
	}},
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 18}, {DustType::Fast, 10}, {DustType::Heavy, 6}}, 36, 32.f},
		{{{DustType::Normal, 17}, {DustType::Fast, 6}, {DustType::Heavy, 7}, {DustType::Split, 7}}, 45, 34.f},
		{{{DustType::Normal, 17}, {DustType::Fast, 12}, {DustType::Heavy, 8}, {DustType::Split, 8}}, 55, 35.f},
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
