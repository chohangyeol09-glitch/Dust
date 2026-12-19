#pragma once
struct DustInfo
{
	const wchar_t* name;
	float size;               
	float speed;
	float mass;
	int score;
	const wchar_t* textureKey;
	int frameCount;           
	DustSkill skill = DustSkill::None;
	float skillDelay = 0.f;
	int moneyRate = 1;
};

struct DustSpawnInfo
{
	DustType type;
	int count;
};

struct RoundInfo
{
	vector<DustSpawnInfo> spawns;
	int targetValue;
	float timeLimit;
};

struct StageInfo
{
	const wchar_t* bgTextureKey;
	vector<RoundInfo> rounds;
	float moneyRate = 1.f;
};

struct UpgradeNodeInfo
{
	const wchar_t* name;
	const wchar_t* desc;
	int column;
	int row;
	vector<int> prereqs;
	int cost;
	int maxLevel;
	StatType stat;
	float valuePerLevel;
};

struct AbilityInfo
{
	const wchar_t* name;
	StatType stat;
	float value;
	StatType stat2 = StatType::END;
	float value2 = 0.f;
};