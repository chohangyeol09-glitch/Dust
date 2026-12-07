#pragma once
enum class Layer
{
	BackGround,
	Default,
	Player,
	PlayerBullet,
	EnemyBullet,
	Wall,
	Dust,
	UI,
	Effect,
	END
};

enum class BrushType
{
	Hollow,      
	Pink,
	White,       
	Wall,        
	NormalDust,  
	Button,      
	ButtonHover, 
	ButtonLocked,
	FastDust,     // gray
	HeavyDust,    // orange
	SplitterDust, // pink
	Orange,       // upgrade node maxed
	END
};

enum class PenType
{
	Green,
	Red,
	Black,        
	ButtonHover,  
	Link,         // upgrade tree line (locked)
	LinkActive,   // upgrade tree line (parent bought)
	END
};

enum class FontType
{

};

enum class DustType
{
	Normal,
	Fast,
	Heavy,
	Splitter,
	END
};

// special behavior of a dust type (Dust::RunEffect switch)
enum class DustEffect
{
	None,
	Split,   // after effectDelay: disappear and spawn childCount x childType
};

// permanent upgrade stats (GameManager::GetStat)
enum class StatType
{
	PushRadius,      // MousePusher radius (px)
	RoundTime,       // bonus seconds added to every round
	MoneyMultiplier, // money gained per caught dust = score * this
	DustSpeed,       // dust move speed multiplier
	END
};

enum class GameState
{
	Playing,
	SelectAbility,
	Result
};