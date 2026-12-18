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
		{{{DustType::Normal, 18}, {DustType::Fast, 9}, {DustType::Heavy, 5}, {DustType::Stain, 2}}, 51, 29.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 6}, {DustType::Heavy, 6}, {DustType::Split, 6}, {DustType::Stain, 2}}, 62, 31.f},
		{{{DustType::Normal, 15}, {DustType::Fast, 11}, {DustType::Heavy, 6}, {DustType::Split, 7}, {DustType::Stain, 3}}, 72, 32.f},
	}, 1.5f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 24}, {DustType::Fast, 12}, {DustType::Heavy, 6}, {DustType::Stain, 2}}, 65, 31.f},
		{{{DustType::Normal, 20}, {DustType::Fast, 8}, {DustType::Heavy, 7}, {DustType::Split, 8}, {DustType::Stain, 3}}, 80, 33.f},
		{{{DustType::Normal, 21}, {DustType::Fast, 14}, {DustType::Heavy, 7}, {DustType::Split, 9}, {DustType::Stain, 3}}, 90, 34.f},
	}, 1.4f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 28}, {DustType::Fast, 16}, {DustType::Heavy, 7}, {DustType::Stain, 3}}, 82, 33.f},
		{{{DustType::Normal, 26}, {DustType::Fast, 11}, {DustType::Heavy, 8}, {DustType::Split, 10}, {DustType::Stain, 3}}, 100, 35.f},
		{{{DustType::Normal, 25}, {DustType::Fast, 18}, {DustType::Heavy, 9}, {DustType::Split, 11}, {DustType::Stain, 4}}, 115, 36.f},
	}, 1.3f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 35}, {DustType::Fast, 20}, {DustType::Heavy, 8}, {DustType::Stain, 3}}, 100, 35.f},
		{{{DustType::Normal, 31}, {DustType::Fast, 14}, {DustType::Heavy, 10}, {DustType::Split, 12}, {DustType::Stain, 4}}, 126, 37.f},
		{{{DustType::Normal, 32}, {DustType::Fast, 23}, {DustType::Heavy, 10}, {DustType::Split, 14}, {DustType::Stain, 4}}, 143, 38.f},
	}, 1.2f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 41}, {DustType::Fast, 24}, {DustType::Heavy, 10}, {DustType::Stain, 4}}, 124, 37.f},
		{{{DustType::Normal, 38}, {DustType::Fast, 18}, {DustType::Heavy, 11}, {DustType::Split, 15}, {DustType::Stain, 4}}, 152, 39.f},
		{{{DustType::Normal, 38}, {DustType::Fast, 28}, {DustType::Heavy, 12}, {DustType::Split, 16}, {DustType::Stain, 5}}, 173, 40.f},
	}, 1.1f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 50}, {DustType::Fast, 29}, {DustType::Heavy, 11}, {DustType::Stain, 4}}, 146, 39.f},
		{{{DustType::Normal, 45}, {DustType::Fast, 22}, {DustType::Heavy, 13}, {DustType::Split, 18}, {DustType::Stain, 5}}, 185, 41.f},
		{{{DustType::Normal, 44}, {DustType::Fast, 34}, {DustType::Heavy, 14}, {DustType::Split, 20}, {DustType::Stain, 6}}, 210, 42.f},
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
