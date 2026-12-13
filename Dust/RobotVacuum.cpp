#include "pch.h"
#include "RobotVacuum.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "GDISelector.h"
#include "Dust.h"

constexpr float BASE_DURATION = 3.f;
constexpr float BASE_SPEED = 150.f;
constexpr float BASE_SIZE = 32.f;

RobotVacuum::RobotVacuum()
{
	AddComponent<CircleCollider>()->SetTrigger(true);   
	s_all.push_back(this);
}

RobotVacuum::~RobotVacuum()
{
	std::erase(s_all, this);
}

RobotVacuum* RobotVacuum::Spawn(Vec2 pos, Vec2 dir)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return nullptr;

	GameManager* gm = GET_SINGLE(GameManager);
	float size = BASE_SIZE * (1.f + gm->GetStat(StatType::RobotSize));

	RobotVacuum* robot = scene->AddObject<RobotVacuum>(Layer::Skill);
	robot->SetPos(pos);
	robot->SetSize({ size, size });
	robot->m_dir = dir.Normalized();
	robot->m_speed = BASE_SPEED * (1.f + gm->GetStat(StatType::RobotSpeed));
	robot->m_timeLeft = BASE_DURATION + gm->GetStat(StatType::RobotDuration);
	return robot;
}

void RobotVacuum::DestroyAll()
{
	for (RobotVacuum* robot : s_all)
		robot->Destroy();
}

void RobotVacuum::Update()
{
	m_timeLeft -= fDT;
	if (m_timeLeft <= 0.f)
	{
		Destroy();
		return;
	}
	Translate(m_dir * (m_speed * fDT));
	Bounce();
}

void RobotVacuum::Bounce()
{
	Vec2 pos = GetPos();
	float r = GetSize().x / 2.f;

	if (pos.x < r) 
	{
		pos.x = r;
		m_dir.x = std::abs(m_dir.x); 
	}
	else if (pos.x > WINDOW_WIDTH - r)
	{
		pos.x = WINDOW_WIDTH - r;   
		m_dir.x = -std::abs(m_dir.x); 
	}
	if (pos.y < r) 
	{ 
		pos.y = r;
		m_dir.y = std::abs(m_dir.y); 
	}
	else if (pos.y > WINDOW_HEIGHT - r) 
	{ 
		pos.y = WINDOW_HEIGHT - r;  
		m_dir.y = -std::abs(m_dir.y); 
	}

	SetPos(pos);
}

void RobotVacuum::OnCollisionEnter(Collider* other)
{
	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust != nullptr)
		dust->Catch(); 
}

void RobotVacuum::Render(HDC hdc)
{
	GDISelector brush(hdc, BrushType::Gray);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
}