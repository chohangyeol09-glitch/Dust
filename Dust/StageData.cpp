#include "pch.h"
#include "StageData.h"

const vector<StageInfo> STAGES =
{
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 10}}, 5, 13.f},
		{{{DustType::Normal, 15}}, 8, 16.f},
	}, 1.0f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 12}, {DustType::Heavy, 1}}, 10, 18.f},
		{{{DustType::Normal, 13}, {DustType::Heavy, 3}}, 14, 23.f},
	}, 1.2f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 5}, {DustType::Heavy, 2}}, 20, 25.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 3}, {DustType::Split, 4}}, 20, 27.f},
		{{{DustType::Normal, 12}, {DustType::Fast, 6}, {DustType::Heavy, 3}, {DustType::Split, 4}}, 32, 27.f},
	}, 1.4f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}, {DustType::Fast, 6}, {DustType::Heavy, 3}}, 30, 26.f},
		{{{DustType::Normal, 14}, {DustType::Heavy, 4}, {DustType::Split, 4}}, 38, 28.f},
		{{{DustType::Normal, 14}, {DustType::Fast, 7}, {DustType::Heavy, 4}, {DustType::Split, 4}}, 47, 29.f},
	}, 1.5f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 22}, {DustType::Fast, 9}, {DustType::Heavy, 5}}, 51, 29.f},
		{{{DustType::Normal, 20}, {DustType::Fast, 6}, {DustType::Heavy, 6}, {DustType::Split, 6}}, 62, 31.f},
		{{{DustType::Normal, 21}, {DustType::Fast, 11}, {DustType::Heavy, 6}, {DustType::Split, 7}}, 72, 32.f},
	}, 1.5f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 28}, {DustType::Fast, 12}, {DustType::Heavy, 6}}, 65, 31.f},
		{{{DustType::Normal, 26}, {DustType::Fast, 8}, {DustType::Heavy, 7}, {DustType::Split, 8}}, 80, 33.f},
		{{{DustType::Normal, 27}, {DustType::Fast, 14}, {DustType::Heavy, 7}, {DustType::Split, 9}}, 90, 34.f},
	}, 1.4f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 34}, {DustType::Fast, 16}, {DustType::Heavy, 7}}, 82, 33.f},
		{{{DustType::Normal, 32}, {DustType::Fast, 11}, {DustType::Heavy, 8}, {DustType::Split, 10}}, 100, 35.f},
		{{{DustType::Normal, 33}, {DustType::Fast, 18}, {DustType::Heavy, 9}, {DustType::Split, 11}}, 115, 36.f},
	}, 1.3f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 41}, {DustType::Fast, 20}, {DustType::Heavy, 8}}, 100, 35.f},
		{{{DustType::Normal, 39}, {DustType::Fast, 14}, {DustType::Heavy, 10}, {DustType::Split, 12}}, 126, 37.f},
		{{{DustType::Normal, 40}, {DustType::Fast, 23}, {DustType::Heavy, 10}, {DustType::Split, 14}}, 143, 38.f},
	}, 1.2f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 49}, {DustType::Fast, 24}, {DustType::Heavy, 10}}, 124, 37.f},
		{{{DustType::Normal, 46}, {DustType::Fast, 18}, {DustType::Heavy, 11}, {DustType::Split, 15}}, 152, 39.f},
		{{{DustType::Normal, 48}, {DustType::Fast, 28}, {DustType::Heavy, 12}, {DustType::Split, 16}}, 173, 40.f},
	}, 1.1f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 58}, {DustType::Fast, 29}, {DustType::Heavy, 11}}, 146, 39.f},
		{{{DustType::Normal, 55}, {DustType::Fast, 22}, {DustType::Heavy, 13}, {DustType::Split, 18}}, 185, 41.f},
		{{{DustType::Normal, 56}, {DustType::Fast, 34}, {DustType::Heavy, 14}, {DustType::Split, 20}}, 210, 42.f},
	}, 1.0f },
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
