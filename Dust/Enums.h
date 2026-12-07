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
	// [TODO A-6] FastDust, HeavyDust, SplitterDust (먼지 색) / [TODO B-6] Orange (강화 최대 노드) 추가
	END
};

enum class PenType
{
	// [TODO B-6] Link, LinkActive (강화 연결선) 를 END 앞에 추가
	Green,
	Red,
	Black,        
	ButtonHover,  
	END
};

enum class FontType
{

};

enum class DustType
{
	Normal,
	// [TODO A-1] Fast, Heavy, Splitter 추가 (END 앞에)
	END
};

// [TODO A-1] enum class DustEffect { None, Split } 추가
// [TODO B-2] enum class StatType { PushRadius, RoundTime, MoneyMultiplier, DustSpeed, END } 추가

enum class GameState
{
	Playing,
	SelectAbility,
	Result
};