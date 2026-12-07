#pragma once
// [TODO A-2] DustInfo 위에 struct DustAnimInfo (스프라이트 정보) 추가
struct DustInfo
{
	const char* name;
	float size;
	float speed;
	float mass;
	int score;
	BrushType brush;
	// [TODO A-2] 기본값 있는 필드 추가: effect, effectDelay, childType, childCount, anim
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

// [TODO B-2] 파일 끝에 struct UpgradeNodeInfo 추가
struct StageInfo
{
	vector<RoundInfo> rounds;
};