#pragma once
struct DustInfo
{
	const char* name;
	float size;
	float speed;
	float mass;
	int score;
	BrushType brush;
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
	vector<RoundInfo> rounds;
};