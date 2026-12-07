#pragma once
struct DustInfo
{
	const char* name;
	float size;
	float speed;
	float mass;
	int score;
	BrushType brush;
	DustSkill skill = DustSkill::None;
	float skillDelay = 0.f;
	DustType childType = DustType::Normal;
	int childCount = 0;
	DustAnimInfo anim = {};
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

struct DustAnimInfo
{
	const wchar_t* textureKey = nullptr; 
	float left = 0.f;
	float top = 0.f;
	float frameWidth = 0.f; 
	float frameHeight = 0.f;
	int frameCount = 1;
	float frameTime = 0.1f;
};