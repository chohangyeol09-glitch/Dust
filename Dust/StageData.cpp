#include "pch.h"
#include "StageData.h"
#include "DustData.h"

constexpr int ENDLESS_BASE_COUNT = 30;
constexpr int ENDLESS_COUNT_STEP = 8;
constexpr int ENDLESS_MAX_COUNT = 250;
constexpr float ENDLESS_SCALE_STEP = 0.03f;
constexpr float ENDLESS_MIN_SCALE = 0.6f;
constexpr float ENDLESS_TIME = 27.f;
constexpr float ENDLESS_QUOTA_BASE = 0.9f;
constexpr float ENDLESS_QUOTA_STEP = 0.1f;
constexpr float ENDLESS_QUOTA_ACCEL = 0.008f;
constexpr int ENDLESS_SPLIT_ROUND = 2;
constexpr int ENDLESS_STAIN_ROUND = 4;

const StageInfo ENDLESS_STAGE = { L"BG_Floor_Wood", {}, 0.7f };

const vector<StageInfo> STAGES =
{
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 14}}, 5, 18.f},
		{{{DustType::Normal, 20}}, 7, 18.f},
	}, 1.0f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 16}, {DustType::Heavy, 2}}, 9, 18.f},
		{{{DustType::Normal, 18}, {DustType::Heavy, 4}}, 13, 18.f},
	}, 1.2f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 18}, {DustType::Fast, 7}, {DustType::Heavy, 3}}, 17, 18.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 5}, {DustType::Split, 5}}, 17, 18.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 8}, {DustType::Heavy, 4}, {DustType::Split, 5}}, 26, 18.f},
	}, 1.1f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 19}, {DustType::Fast, 8}, {DustType::Heavy, 4}}, 25, 18.f},
		{{{DustType::Normal, 18}, {DustType::Heavy, 5}, {DustType::Split, 6}}, 30, 18.f},
		{{{DustType::Normal, 18}, {DustType::Fast, 9}, {DustType::Heavy, 5}, {DustType::Split, 6}}, 37, 18.f},
	}, 1.1f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 18}, {DustType::Fast, 9}, {DustType::Heavy, 5}, {DustType::Stain, 2}}, 51, 19.f},
		{{{DustType::Normal, 16}, {DustType::Fast, 6}, {DustType::Heavy, 6}, {DustType::Split, 6}, {DustType::Stain, 2}}, 62, 21.f},
		{{{DustType::Normal, 15}, {DustType::Fast, 11}, {DustType::Heavy, 6}, {DustType::Split, 7}, {DustType::Stain, 3}}, 72, 21.f},
	}, 1.2f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 24}, {DustType::Fast, 12}, {DustType::Heavy, 6}, {DustType::Stain, 2}}, 65, 21.f},
		{{{DustType::Normal, 20}, {DustType::Fast, 8}, {DustType::Heavy, 7}, {DustType::Split, 8}, {DustType::Stain, 3}}, 80, 22.f},
		{{{DustType::Normal, 21}, {DustType::Fast, 14}, {DustType::Heavy, 7}, {DustType::Split, 9}, {DustType::Stain, 3}}, 90, 23.f},
	}, 1.0f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 28}, {DustType::Fast, 16}, {DustType::Heavy, 7}, {DustType::Stain, 3}}, 82, 22.f},
		{{{DustType::Normal, 26}, {DustType::Fast, 11}, {DustType::Heavy, 8}, {DustType::Split, 10}, {DustType::Stain, 3}}, 100, 23.f},
		{{{DustType::Normal, 25}, {DustType::Fast, 18}, {DustType::Heavy, 9}, {DustType::Split, 11}, {DustType::Stain, 4}}, 115, 24.f},
	}, 0.9f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 35}, {DustType::Fast, 20}, {DustType::Heavy, 8}, {DustType::Stain, 3}}, 100, 23.f},
		{{{DustType::Normal, 31}, {DustType::Fast, 14}, {DustType::Heavy, 10}, {DustType::Split, 12}, {DustType::Stain, 4}}, 126, 25.f},
		{{{DustType::Normal, 32}, {DustType::Fast, 23}, {DustType::Heavy, 10}, {DustType::Split, 14}, {DustType::Stain, 4}}, 143, 25.f},
	}, 0.8f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 41}, {DustType::Fast, 24}, {DustType::Heavy, 10}, {DustType::Stain, 4}}, 124, 25.f},
		{{{DustType::Normal, 38}, {DustType::Fast, 18}, {DustType::Heavy, 11}, {DustType::Split, 15}, {DustType::Stain, 4}}, 152, 26.f},
		{{{DustType::Normal, 38}, {DustType::Fast, 28}, {DustType::Heavy, 12}, {DustType::Split, 16}, {DustType::Stain, 5}}, 173, 27.f},
	}, 0.75f },
	{ L"BG_Floor_Wood",{
		{{{DustType::Normal, 50}, {DustType::Fast, 29}, {DustType::Heavy, 11}, {DustType::Stain, 4}}, 146, 26.f},
		{{{DustType::Normal, 45}, {DustType::Fast, 22}, {DustType::Heavy, 13}, {DustType::Split, 18}, {DustType::Stain, 5}}, 185, 27.f},
		{{{DustType::Normal, 44}, {DustType::Fast, 34}, {DustType::Heavy, 14}, {DustType::Split, 20}, {DustType::Stain, 6}}, 210, 28.f},
	}, 0.7f },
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

const StageInfo* StageData::GetEndlessStage()
{
	return &ENDLESS_STAGE;
}

float StageData::GetEndlessScale(int roundIndex)
{
	return std::max(1.f - ENDLESS_SCALE_STEP * roundIndex, ENDLESS_MIN_SCALE);
}

RoundInfo StageData::MakeEndlessRound(int roundIndex)
{
	const float r = (float)roundIndex;
	const int total = std::min(ENDLESS_BASE_COUNT + ENDLESS_COUNT_STEP * roundIndex, ENDLESS_MAX_COUNT);

	int fast = (int)(total * std::min(0.15f + 0.005f * r, 0.25f));
	int heavy = (int)(total * std::min(0.05f + 0.005f * r, 0.15f));
	int split = (roundIndex >= ENDLESS_SPLIT_ROUND) ? (int)(total * std::min(0.05f + 0.007f * r, 0.20f)) : 0;
	int stain = (roundIndex >= ENDLESS_STAIN_ROUND) ? (int)(total * std::min(0.02f + 0.002f * r, 0.06f)) : 0;
	int normal = total - fast - heavy - split - stain;

	RoundInfo round;
	round.spawns = { {DustType::Normal, normal}, {DustType::Fast, fast}, {DustType::Heavy, heavy},
		{DustType::Split, split}, {DustType::Stain, stain} };
	round.timeLimit = ENDLESS_TIME;

	int scoreSum = 0;
	for (const DustSpawnInfo& spawn : round.spawns)
		scoreSum += DustData::GetInfo(spawn.type).score * spawn.count;
	float quotaRate = ENDLESS_QUOTA_BASE + ENDLESS_QUOTA_STEP * r + ENDLESS_QUOTA_ACCEL * r * r;
	round.targetValue = (int)(scoreSum * quotaRate);
	return round;
}
