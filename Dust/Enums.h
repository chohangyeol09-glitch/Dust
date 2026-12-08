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
	Gray,        
	Black,  
	Orange, 
	LightOrange, 
	LightGray,
	END
};

enum class PenType
{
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
	Fast,
	Heavy,
	Split,
	END
};

enum class DustSkill
{
	None,
	Split
};

enum class GameState
{
	Playing,
	SelectAbility,
	Result
};