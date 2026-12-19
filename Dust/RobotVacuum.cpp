#include "pch.h"
#include "RobotVacuum.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "GDISelector.h"
#include "ResourceManager.h"
#include "Dust.h"
#include "Wall.h"
#include "PopupText.h"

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
	float scale = gm->GetWorldScale();
	float size = BASE_SIZE * scale * (1.f + gm->GetStat(StatType::RobotSize));

	RobotVacuum* robot = scene->AddObject<RobotVacuum>(Layer::Skill);
	robot->SetPos(pos);
	robot->SetSize({ size, size });
	robot->m_dir = dir.Normalized();
	robot->m_speed = BASE_SPEED * scale * (1.f + gm->GetStat(StatType::RobotSpeed));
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
}

void RobotVacuum::Bounce(Wall* wall)
{
	Vec2 pos = GetPos();
	Vec2 wallPos = wall->GetPos();

	if (wall->GetSize().x > wall->GetSize().y)   
		m_dir.y = -m_dir.y;						 
	else 
		m_dir.x = -m_dir.x;
}


void RobotVacuum::OnCollisionEnter(Collider* other)
{
	Object* owner = other->GetOwner();
	if (Wall* wall = dynamic_cast<Wall*>(owner))
	{
		Bounce(wall);
		return;
	}
	if (Dust* dust = dynamic_cast<Dust*>(owner))
	{
		if (dust->IsTrapped())	// 흔적에 갇힌 먼지는 물걸레로 닦아야 잡을 수 있음
			return;
		int score = dust->Catch();
		if (score > 0)
			PopupText::Spawn(dust->GetPos(), L"+" + std::to_wstring(score), RGB(255, 220, 80));
	}
}

void RobotVacuum::Render(HDC hdc)
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"RobotVacuum");
	if (tex == nullptr)
	{
		GDISelector brush(hdc, BrushType::Gray);
		Utils::DrawEllipse(hdc, GetPos(), GetSize());
		return;
	}
	float deg = RadToDeg(std::atan2(m_dir.y, m_dir.x));
	Utils::DrawTextureRotated(hdc, tex, GetPos(), GetSize(), deg);
}