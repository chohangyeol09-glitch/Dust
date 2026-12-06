#include "pch.h"
#include "Dust.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "DustData.h"
#include "Random.h"

constexpr float DUST_AIR_DRAG = 3.f;      
constexpr float DUST_MAX_SPEED = 1000.f;  
constexpr float TURN_TIME_MIN = 1.f;      
constexpr float TURN_TIME_MAX = 3.f;      

Dust::Dust()
{
	m_rigidbody = AddComponent<Rigidbody>();
	m_rigidbody->SetUseGravity(false);
	m_rigidbody->SetFriction(0.f);
	m_rigidbody->SetAirDrag(DUST_AIR_DRAG);
	m_rigidbody->SetMaxVelocity({ DUST_MAX_SPEED, DUST_MAX_SPEED });
	AddComponent<CircleCollider>();

	s_all.push_back(this);
	Setup(DustType::Normal);
}

Dust::~Dust()
{
	std::erase(s_all, this);
}

Dust* Dust::Spawn(DustType type, Vec2 pos)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return nullptr;
	Dust* dust = scene->AddObject<Dust>(Layer::Dust);
	dust->SetPos(pos);
	dust->Setup(type);
	return dust;
}

int Dust::GetAliveCount()
{
	return (int)std::count_if(s_all.begin(), s_all.end(),
		[](const Dust* dust) { return !dust->IsDead(); });
}

void Dust::Setup(DustType type)
{
	m_info = &DustData::GetInfo(type);
	SetSize({ m_info->size, m_info->size });
	m_rigidbody->SetMass(m_info->mass);
	ChangeDirection();
}

void Dust::Update()
{
	m_turnTimer -= fDT;
	if (m_turnTimer <= 0.f)
		ChangeDirection();
}

void Dust::FixedUpdate(float dt)
{
	float force = m_info->speed * m_info->mass * DUST_AIR_DRAG;
	m_rigidbody->AddForce(m_moveDir * force);
}

void Dust::Render(HDC hdc)
{
	Vec2 pos = GetPos();
	float d = GetSize().x;
	GDISelector body(hdc, m_info->brush);
	Utils::DrawEllipse(hdc, pos, GetSize());
}

void Dust::Catch()
{
	if (IsDead())
		return;
	Destroy();
	GameManager* gm = GET_SINGLE(GameManager);
	gm->AddScore(m_info->score);  
	gm->AddMoney(m_info->score);  
}

void Dust::ChangeDirection()
{
	m_moveDir = Random::Direction();
	m_turnTimer = Random::Range(TURN_TIME_MIN, TURN_TIME_MAX);
}