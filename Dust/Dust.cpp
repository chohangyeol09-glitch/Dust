#include "pch.h"
#include "Dust.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "DustData.h"
#include "Random.h"
#include "Animator.h"

constexpr float DUST_AIR_DRAG = 3.f;      
constexpr float DUST_MAX_SPEED = 1000.f;  
constexpr float TURN_TIME_MIN = 1.f;      
constexpr float TURN_TIME_MAX = 3.f;      
constexpr float SPLIT_SPEED = 220.f;      // outward speed of split children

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
	m_effectTimer = m_info->effectDelay;
	SetupAnimation();
	ChangeDirection();
}

void Dust::SetupAnimation()
{
	m_useSprite = false;
	const DustAnimInfo& anim = m_info->anim;
	if (anim.textureKey == nullptr)
	{
		if (m_animator != nullptr)
			m_animator->Stop();
		return;
	}

	if (m_animator == nullptr)
		m_animator = AddComponent<Animator>();

	// clip name = texture key, so each type's clip is added only once
	wstring clipName = anim.textureKey;
	if (m_animator->FindAnimation(clipName) == nullptr)
	{
		m_animator->AddAnimation(clipName, anim.textureKey,
			{ anim.left, anim.top }, { anim.frameWidth, anim.frameHeight },
			{ anim.frameWidth, 0.f }, anim.frameCount, anim.frameTime, true);
	}

	// texture missing -> AddAnimation returned nullptr -> fall back to ellipse
	if (m_animator->FindAnimation(clipName) == nullptr)
	{
		m_animator->Stop();
		return;
	}
	m_animator->Play(clipName);
	m_useSprite = true;
}

void Dust::Update()
{
	m_turnTimer -= fDT;
	if (m_turnTimer <= 0.f)
		ChangeDirection();

	if (m_info->effect != DustEffect::None)
	{
		m_effectTimer -= fDT;
		if (m_effectTimer <= 0.f)
			RunEffect();
	}
}

void Dust::FixedUpdate(float dt)
{
	float speed = m_info->speed * GET_SINGLE(GameManager)->GetStat(StatType::DustSpeed);
	float force = speed * m_info->mass * DUST_AIR_DRAG;
	m_rigidbody->AddForce(m_moveDir * force);
}

void Dust::Render(HDC hdc)
{
	if (m_useSprite)
		return;   // Animator (component) draws the sprite
	GDISelector body(hdc, m_info->brush);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
}

void Dust::Catch()
{
	if (IsDead())
		return;
	Destroy();
	GameManager* gm = GET_SINGLE(GameManager);
	gm->AddScore(m_info->score);
	int money = (int)std::round(m_info->score * gm->GetStat(StatType::MoneyMultiplier));
	gm->AddMoney(std::max(money, 1));
}

void Dust::RunEffect()
{
	if (IsDead())
		return;
	switch (m_info->effect)
	{
	case DustEffect::Split:
		Split();
		break;
	case DustEffect::None:
	default:
		break;
	}
}

void Dust::Split()
{
	// disappear without score, spawn children in a ring and push them outward
	Destroy();
	int count = m_info->childCount;
	if (count <= 0)
		return;

	const Vec2 center = GetPos();
	const float ringRadius = m_info->size / 2.f;
	const float childRadius = DustData::GetInfo(m_info->childType).size / 2.f;
	const float startAngle = Random::Range(0.f, 2.f * PI);
	for (int i = 0; i < count; ++i)
	{
		Vec2 dir = Vec2::FromAngle(startAngle + 2.f * PI * i / count);
		Vec2 pos = center + dir * ringRadius;
		pos.x = std::clamp(pos.x, childRadius, WINDOW_WIDTH - childRadius);
		pos.y = std::clamp(pos.y, childRadius, WINDOW_HEIGHT - childRadius);

		Dust* child = Spawn(m_info->childType, pos);
		if (child == nullptr)
			continue;
		// AddImpulse divides by mass -> multiply to get the same speed for any mass
		child->m_rigidbody->AddImpulse(dir * (SPLIT_SPEED * child->m_rigidbody->GetMass()));
		child->m_moveDir = dir;
	}
}

void Dust::ChangeDirection()
{
	m_moveDir = Random::Direction();
	m_turnTimer = Random::Range(TURN_TIME_MIN, TURN_TIME_MAX);
}