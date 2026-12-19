#pragma once
enum class Layer
{
	BackGround,
	Stain,
	Default,
	Dust,
	Player,
	PlayerBullet,
	EnemyBullet,
	Wall,
	Skill,
	Effect,
	UI,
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
	Blue,
	LightBlue,
	Green,
	Red,
	Yellow,
	END
};

enum class PenType
{
	Green,
	Red,
	Black,        
	ButtonHover,
	LinkOn,
	LinkOff,
	END
};

enum class FontType
{
	Title,
	UI, 
	Popup,
	END
};

enum class DustType
{
	Normal,
	Fast,
	Heavy,
	Split,
	Stain,
	Golden,
	SplitSmall,
	END
};

enum class DustSkill
{
	None,
	Split,
	LeaveStain
};

enum class GameState
{
	Playing,
	SelectAbility,
	Result
};

enum class StatType
{
	BroomRadius,          
	BroomPower,           
	SkillCooldown,        
	UnlockRobotVacuum,    
	RobotDuration,        
	RobotSpeed,           
	RobotSize,            
	UnlockVacuum,         
	VacuumRadius,         
	VacuumPower,          
	UnlockWeapon2,        
	DustPanSize,          
	MagnetDustPan,        
	MagnetRadius,         
	GoldRate,             
	BonusScore,           
	RoundTime,            
	ChoiceCount,          
	GoldenChance,
	DustPanSpeed,
	RobotCount,
	BroomGather,
	QuotaRate,
	DustSpeed,
	DustMass,
	END
};

enum class EffectType
{
	BroomEffect,
	Vacuum,
	END
};