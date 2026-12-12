#pragma once
enum class Layer
{
	BackGround,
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
	BroomRadius,          // ���� +%
	BroomPower,           // �̴� �� +%
	SkillCooldown,        // ��� ��ų ��ٿ� -% (���� ����)
	UnlockRobotVacuum,    // �ر���
	RobotDuration,        // ���� �ð� +��
	RobotSpeed,           // �̵� �ӵ� +%
	RobotSize,            // ũ��(������ �ε����� ����) +%
	UnlockVacuum,         // �ر���
	VacuumRadius,         // ���Ƶ��̴� ���� +%
	VacuumPower,          // �����ޱ� ������ ������ �� +%
	UnlockWeapon2,        // �ر��� (���Ⱑ �������� �̸� ����)
	DustPanSize,          // ũ�� +%
	MagnetDustPan,        // �ر���: �ֺ� ���� ������
	MagnetRadius,         // �ڼ� ���� +%
	GoldRate,             // ��� ȹ�淮 +%
	BonusScore,           // ������ ���� +1
	RoundTime,            // ���� �ð� +��
	ChoiceCount,          // �ɷ� ������ +1
	END
};