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
	END
};

enum class GameState
{
	Playing,
	SelectAbility,
	Result
};