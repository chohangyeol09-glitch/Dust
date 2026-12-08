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
	LinkOn,
	LinkOff,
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

enum class StatType
{
	BroomRadius,          // 범위 +%
	BroomPower,           // 미는 힘 +%
	SkillCooldown,        // 모든 스킬 쿨다운 -% (값은 음수)
	UnlockRobotVacuum,    // 해금형
	RobotDuration,        // 유지 시간 +초
	RobotSpeed,           // 이동 속도 +%
	RobotSize,            // 크기(먼지와 부딪히는 판정) +%
	UnlockVacuum,         // 해금형
	VacuumRadius,         // 빨아들이는 범위 +%
	VacuumPower,          // 쓰레받기 쪽으로 보내는 힘 +%
	UnlockWeapon2,        // 해금형 (무기가 정해지면 이름 변경)
	DustPanSize,          // 크기 +%
	MagnetDustPan,        // 해금형: 주변 먼지 끌어당김
	MagnetRadius,         // 자석 범위 +%
	GoldRate,             // 골드 획득량 +%
	BonusScore,           // 먼지당 점수 +1
	RoundTime,            // 라운드 시간 +초
	ChoiceCount,          // 능력 선택지 +1
	END
};

enum class PrereqRule 
{
	All,
	Any 
};