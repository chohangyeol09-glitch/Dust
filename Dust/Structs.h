#pragma once
// sprite animation hook for a dust type.
// textureKey == nullptr -> no sprite, Dust draws an ellipse with DustInfo::brush.
// Texture must be registered in ResourceManager::RegisterTextures (magenta = transparent).
struct DustAnimInfo
{
	const wchar_t* textureKey = nullptr; // ResourceManager texture key
	float left = 0.f;        // first frame left-top in the sheet
	float top = 0.f;
	float frameWidth = 0.f;  // one frame size in the sheet
	float frameHeight = 0.f;
	int frameCount = 1;      // frames laid out horizontally (step = frameWidth)
	float frameTime = 0.1f;
};

struct DustInfo
{
	const char* name;
	float size;
	float speed;
	float mass;
	int score;
	BrushType brush;
	// optional (defaults keep old rows compiling)
	DustEffect effect = DustEffect::None;
	float effectDelay = 0.f;              // seconds after spawn until effect runs
	DustType childType = DustType::Normal; // Split: child type
	int childCount = 0;                   // Split: how many children
	DustAnimInfo anim = {};               // sprite (empty = ellipse)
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

struct UpgradeNodeInfo
{
	const wchar_t* name;
	int column;            // x = LEFT_MARGIN + column * COL_GAP (world)
	int row;               // y = WINDOW_HEIGHT / 2 + row * ROW_GAP
	vector<int> prereqs;   // node ids; ALL need level >= 1 to unlock
	int cost;              // money per level
	int maxLevel;
	StatType stat;
	float valuePerLevel;
};