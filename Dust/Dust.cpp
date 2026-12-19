#include "pch.h"
#include "Dust.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "DustData.h"
#include "Random.h"
#include "Animator.h"
#include "ResourceManager.h"
#include "DustPan.h"
#include "SoundManager.h"
#include "Stain.h"
#include "PopupText.h"

constexpr float AIR_DRAG = 3.f;
constexpr float MAX_SPEED = 1000.f;
constexpr float TURN_TIME_MIN = 1.f;
constexpr float TURN_TIME_MAX = 3.f;
constexpr int SPLIT_COUNT = 2;
constexpr float SPLIT_SPEED = 200.f;
constexpr float SPLIT_OFFSET = 8.f;
constexpr float FRAME_TIME = 0.1f;
constexpr DustType SPLIT_CHILD = DustType::SplitSmall;
constexpr float STAIN_SIZE = 32.f;	// stain.bmp 16x16 drawn at 2x
constexpr float LOCKED_RADIUS = 10.f;

// shadow: same shape as the current animation frame, drawn dark and see-through
constexpr BYTE  SHADOW_ALPHA = 70;		// 0~255, lower = lighter
constexpr float SHADOW_OFFSET_Y = 0.4f;	// how far down, relative to size
constexpr float SHADOW_SCALE_Y = 0.5f;	// how flat, relative to size

Dust::Dust()
{
	m_rigidbody = AddComponent<Rigidbody>();
	m_rigidbody->SetUseGravity(false);
	m_rigidbody->SetFriction(0.f);
	m_rigidbody->SetAirDrag(AIR_DRAG);
	m_rigidbody->SetMaxVelocity({ MAX_SPEED, MAX_SPEED });
	m_collider = AddComponent<CircleCollider>();
	m_animator = AddComponent<Animator>();

	s_all.push_back(this);
	Setup(DustType::Normal);
}

Dust::~Dust()
{
	if (m_stain != nullptr)
		m_stain->OnTrappedDustGone();
	std::erase(s_all, this);
}

Dust* Dust::Spawn(DustType type, Vec2 pos)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Dust* dust = scene->AddObject<Dust>(Layer::Dust);
	dust->SetPos(pos);
	if (Random::Range(0.f, 1.f) < GET_SINGLE(GameManager)->GetStat(StatType::GoldenChance))
		type = DustType::Golden;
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
	GameManager* gm = GET_SINGLE(GameManager);
	m_scale = gm->GetWorldScale();
	SetSize(Vec2{ m_info->size, m_info->size } * m_scale);
	m_speed = m_info->speed * m_scale * std::max(1.f + gm->GetStat(StatType::DustSpeed), 0.2f);
	m_rigidbody->SetMass(m_info->mass * std::max(1.f + gm->GetStat(StatType::DustMass), 0.2f));
	m_skillTimer = m_info->skillDelay;
	SetupAnimation();
	ChangeDirection();
}

void Dust::Update()
{
	if (IsTrapped())
		return;
	m_turnTimer -= fDT;
	if (m_turnTimer <= 0.f)
		ChangeDirection();

	if (m_info->skill != DustSkill::None)
	{
		m_skillTimer -= fDT;
		if (m_skillTimer <= 0.f)
		{ 
			RunSkill();
			m_skillTimer = m_info->skillDelay;
		}
	}
}

void Dust::FixedUpdate(float dt)
{
	if (IsTrapped())
	{
		SetPos(m_stain->GetPos());
		m_rigidbody->SetVelocity({ 0.f,0.f });
		return;
	}

	float force = m_speed * m_rigidbody->GetMass() * AIR_DRAG;
	m_rigidbody->AddForce(m_moveDir * force);

	if (IsLocked())
		KeepInsidePan();
}


void Dust::SetupAnimation()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(m_info->textureKey);
	if (tex == nullptr)
		return;
	wstring clipName = m_info->textureKey;
	if (m_animator->FindAnimation(clipName) == nullptr)
	{
		int count = std::max(m_info->frameCount, 1);
		float frameW = (float)tex->GetWidth() / count;
		float frameH = (float)tex->GetHeight();
		m_animator->AddAnimation(clipName, m_info->textureKey, { 0.f, 0.f }, { frameW, frameH }, { frameW, 0.f },
			count, FRAME_TIME, true);
	}
	m_animator->Play(clipName);
}

void Dust::Render(HDC hdc)
{
	// Object::Render runs before the Animator draws, so the shadow ends up under the sprite
	Animation* cur = m_animator->GetCurrent();
	if (cur == nullptr)
		return;

	Vec2 size = GetSize();
	Vec2 shadowPos = GetPos() + Vec2{ 0.f, size.y * SHADOW_OFFSET_Y };
	Vec2 shadowSize = { size.x, size.y * SHADOW_SCALE_Y };

	Utils::DrawShadow(hdc, cur->GetTexture(), shadowPos, shadowSize,
		cur->GetFramePos(), cur->GetFrameSize(), SHADOW_ALPHA);
}

void Dust::RunSkill()
{
	switch (m_info->skill)
	{
	case DustSkill::None:
		break;
	case DustSkill::Split:
		Split();
		break;
	case DustSkill::LeaveStain:
		LeaveStain();
		break;
	}
}

void Dust::Split()
{
	GET_SINGLE(SoundManager)->Play("split_" + std::to_string(Random::RangeInt(1, 4)));
	Destroy();  
	Vec2 pos = GetPos();
	float angle = Random::Range(0.f, 2.f * PI);
	for (int i = 0; i < SPLIT_COUNT; ++i)
	{
		Vec2 dir = Vec2::FromAngle(angle + 2.f * PI * i / SPLIT_COUNT);
		Dust* child = Spawn(SPLIT_CHILD, pos + dir * (SPLIT_OFFSET * m_scale));
		child->m_rigidbody->SetVelocity(dir * (SPLIT_SPEED * m_scale));
	}
}

void Dust::LeaveStain()
{
	if (IsLocked())
		return;
	Stain::Spawn(GetPos(), STAIN_SIZE * m_scale);
}

void Dust::KeepInsidePan()
{
	float r = GetSize().x / 2.f;
	Vec2 before = GetPos();
	Vec2 after = m_pan->GetInside(before, r);
	SetPos(after);

	Vec2 vel = m_rigidbody->GetVelocity();
	if (after.x != before.x) vel.x = 0.f;
	if (after.y != before.y) vel.y = 0.f;
	m_rigidbody->SetVelocity(vel);
}

int Dust::Catch()
{
	if (IsDead())
		return 0;
	Destroy();
	GameManager* gm = GET_SINGLE(GameManager);
	int score = m_info->score + (int)gm->GetStat(StatType::BonusScore);
	gm->AddScore(score);  
	gm->EarnMoney(m_info->score * m_info->moneyRate);
	if (m_info->moneyRate > 1)
		PopupText::Spawn(GetPos() + Vec2{ 0.f, -16.f }, L"GOLD x" + std::to_wstring(m_info->moneyRate), RGB(255, 215, 0), 0.f, true);
	return score;
}

void Dust::Lock(DustPan* pan)
{
	m_pan = pan;
	m_rigidbody->SetVelocity({ 0,0 });
	m_collider->SetRadius(LOCKED_RADIUS * m_scale);
	SetLayer(Layer::Default);
	KeepInsidePan();
}

void Dust::Trap(Stain* stain)
{
	m_stain = stain;
	SetPos(stain->GetPos());
	m_rigidbody->SetVelocity({ 0.f, 0.f });
}

void Dust::Release()
{
	m_stain = nullptr;
	ChangeDirection();
}

bool Dust::CanBeTrapped() const
{
	return !IsDead() && !IsLocked() && !IsTrapped()
		&& m_info->skill != DustSkill::LeaveStain;
}

void Dust::ChangeDirection()
{
	m_moveDir = Random::Direction();
	m_turnTimer = Random::Range(TURN_TIME_MIN, TURN_TIME_MAX);
}