#include "pch.h"
#include "MousePusher.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "Animator.h"
#include "Dust.h"
#include "VacuumSkill.h"
#include "GameManager.h"
#include "Effect.h"
#include "Random.h"

//기본값
constexpr float BASE_PUSH_RADIUS = 16.f;
constexpr float BASE_DRIBBLE_RADIUS = 40.f;
constexpr float BASE_PUSH_POWER = 200.f;
constexpr float BASE_PULL_POWER = 26.5f;
constexpr float PULL_UPGRADE_RATE = 2.8f;//빗자루 힘 업그레이드가 당기는 힘에 적용되는 배율
constexpr float BASE_DAMPING = 10.f;
constexpr float BASE_VACUUM_RANGE = 72.f;
constexpr float BASE_VACUUM_POWER = 3.6f;
constexpr float BASE_VACUUM_COOLDOWN = 5.f;

//이펙트 기본값
constexpr float DUST_FX_INTERVAL_MIN = 0.2f;//생성 간격(초)
constexpr float DUST_FX_INTERVAL_MAX = 0.4f;
constexpr float DUST_FX_RADIUS = 18.f;//빗자루 중심에서 얼마나 퍼질지
constexpr float DUST_FX_SIZE_MIN = 10.f;//화면에 그릴 크기
constexpr float DUST_FX_SIZE_MAX = 18.f;


MousePusher::MousePusher()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetIsKinematic(true);//부딪히긴한지만 안 밀리게

	m_collider = AddComponent<CircleCollider>();
	m_collider->SetTrigger(true);

	m_vacuumSkill = AddComponent<VacuumSkill>();

	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"BroomStick_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 1, 0.1f, true);
	m_animator->AddAnimation(L"Sweep", L"BroomStick_m",
		{ 0, 0 }, { 320, 480 }, { 320, 0 }, 2, 0.4f, true)
		->SetEndEvent([this]() { m_animator->Play(L"Idle"); });

	m_animator->Play(L"Idle");
	if (GET_SINGLE(GameManager)->HasUpgrade(StatType::BroomGather))
		m_mode = BroomMode::Dribble;
	RefreshStats();
}

void MousePusher::Update()
{
	if(GET_CHEAT(Key::F8))
		SetMode(m_mode == BroomMode::Push ? BroomMode::Dribble : BroomMode::Push);
	if (GET_CHEAT(Key::F9))
	{
		cout << "야르렁";
		m_vacuumSkill->SetUnlocked(!m_vacuumSkill->IsUnlocked());
	}

	Vec2 mouse = Input::GetMousePos();
	Vec2 move = mouse - GetPos();

	SetPos(mouse);
	m_holding = GET_KEY(Key::LBUTTON);

	if (m_holding)
	{
		m_dustFxTimer -= fDT;
		if (m_dustFxTimer <= 0.f)
		{
			m_dustFxTimer = Random::Range(DUST_FX_INTERVAL_MIN, DUST_FX_INTERVAL_MAX);

			float world = GET_SINGLE(GameManager)->GetWorldScale();
			Vec2 offset = Random::Direction() * (Random::Range(0.f, DUST_FX_RADIUS) * world);
			float size = world * Random::Range(DUST_FX_SIZE_MIN, DUST_FX_SIZE_MAX);
			Effect::Spawn(EffectType::BroomEffect, GetPos() + offset, { size, size });
		}
	}
	else
	{
		m_dustFxTimer = 0;
	}
}

void MousePusher::Render(HDC hdc)
{
	if (GET_KEY(Key::LBUTTON))
		m_animator->Play(L"Sweep");
	else
		m_animator->Play(L"Idle");
	if (m_mode == BroomMode::Dribble)
	{
		GDISelector brush(hdc, BrushType::Hollow);
		GDISelector pen(hdc, PenType::LinkOff);
		float d = m_dribbleRadius * 2.f;
		Utils::DrawEllipse(hdc, GetPos(), { d, d });
	}
}

void MousePusher::OnCollisionStay(Collider* other)
{
	if (!m_holding)
		return;

	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr || dust->IsLocked() || dust->IsTrapped())
		return;

	Rigidbody* rb = dust->GetComponent<Rigidbody>();
	if (rb == nullptr)
		return;

	if (m_mode == BroomMode::Push)
	{
		Vec2 dir = dust->GetPos() - GetPos();
		dir = dir.Normalized();

		Vec2 vel = rb->GetVelocity();
		float along = vel.Dot(dir);
		float pushSpeed = m_pushPower / std::sqrt(rb->GetMass());
		if (along < pushSpeed)
			rb->SetVelocity(vel + dir * (pushSpeed - along));
	}
	else
	{
		Vec2 toBroom = GetPos() - dust->GetPos();
		Vec2 vel = rb->GetVelocity();

		Vec2 accel = toBroom * m_pullPower - vel * m_damping;
		rb->AddForce(accel);
	}
}

void MousePusher::SetMode(BroomMode mode)
{
	m_mode = mode;
	m_collider->SetRadius(
		mode == BroomMode::Push 
		? m_pushRadius 
		: m_dribbleRadius);
	m_collider->SetTrigger(true);
}

void MousePusher::RefreshStats()
{
	GameManager* gm = GET_SINGLE(GameManager);

	float world = gm->GetWorldScale();
	float radius = world * (1.f + gm->GetStat(StatType::BroomRadius));
	m_pushRadius = BASE_PUSH_RADIUS * radius;
	m_dribbleRadius = BASE_DRIBBLE_RADIUS * radius;

	m_pushPower = BASE_PUSH_POWER * world * (1.f + gm->GetStat(StatType::BroomPower));

	float pull = 1.f + gm->GetStat(StatType::BroomPower) * PULL_UPGRADE_RATE;
	m_pullPower = BASE_PULL_POWER * pull;
	m_damping = BASE_DAMPING;

	float rate = std::max(1.f + gm->GetStat(StatType::SkillCooldown), 0.2f);
	m_vacuumSkill->SetCooldown(BASE_VACUUM_COOLDOWN * rate);
	m_vacuumSkill->SetUnlocked(gm->HasUpgrade(StatType::UnlockVacuum));
	m_vacuumSkill->SetRange(BASE_VACUUM_RANGE * world * (1.f + gm->GetStat(StatType::VacuumRadius)));
	m_vacuumSkill->SetPower(BASE_VACUUM_POWER * (1.f + gm->GetStat(StatType::VacuumPower)));

	SetMode(m_mode);
}
