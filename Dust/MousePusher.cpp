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
constexpr float BASE_PUSH_POWER = 1.f;
constexpr float BASE_PULL_POWER = 80.f;
constexpr float BASE_DAMPING = 10.f;
constexpr float MAX_BROOM_SPEED = 1500.f;
//이펙트 기본값
constexpr float DUST_FX_INTERVAL_MIN = 0.2f;// 생성 간격 (초)
constexpr float DUST_FX_INTERVAL_MAX = 0.4f;
constexpr float DUST_FX_RADIUS = 18.f;// 빗자루 중심에서 얼마나 퍼질지
constexpr float DUST_FX_SIZE_MIN = 10.f;// 화면에 그릴 크기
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
	RefreshStats();
}

void MousePusher::Update()
{
	if(GET_KEYDOWN(Key::F8))
		SetMode(m_mode == BroomMode::Push ? BroomMode::Dribble : BroomMode::Push);
	if (GET_KEYDOWN(Key::F9))
	{
		cout << "야르렁";
		m_vacuumSkill->SetUnlocked(!m_vacuumSkill->IsUnlocked());
	}

	Vec2 mouse = Input::GetMousePos();
	Vec2 move = mouse - GetPos();
	if (move.LengthSquared() > 1.f)
	{
		Vec2 newDir = move.Normalized();
		m_dir = (m_dir + (newDir - m_dir) * 0.2f).Normalized();
	}

	Vec2 v{};
	if (fDT > 0.f && m_mode == BroomMode::Push && m_holding)
	{
		v = (mouse - GetPos()) / fDT * m_pushPower;
		if (v.LengthSquared() > MAX_BROOM_SPEED * MAX_BROOM_SPEED)
			v = v.Normalized() * MAX_BROOM_SPEED;
	}
	m_rb->SetVelocity(v);

	//마우스 버튼 누를때만 트리거 꺼서 밀리게
	SetPos(mouse);
	m_holding = GET_KEY(Key::LBUTTON);

	if (m_mode == BroomMode::Push)
		m_collider->SetTrigger(!m_holding);

	if (m_holding)
	{
		m_dustFxTimer -= fDT;
		if (m_dustFxTimer <= 0.f)
		{
			m_dustFxTimer = Random::Range(DUST_FX_INTERVAL_MIN, DUST_FX_INTERVAL_MAX);

			Vec2 offset = Random::Direction() * Random::Range(0.f, DUST_FX_RADIUS);
			float size = Random::Range(DUST_FX_SIZE_MIN, DUST_FX_SIZE_MAX);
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
}

void MousePusher::OnCollisionStay(Collider* other)
{
	if (m_mode != BroomMode::Dribble || !m_holding)
		return;

	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr || dust->IsLocked())
		return;

	Rigidbody* rb = dust->GetComponent<Rigidbody>();
	if (rb == nullptr)
		return;

	Vec2 toBroom = GetPos() - dust->GetPos();
	Vec2 vel = rb->GetVelocity();

	Vec2 accel = toBroom * m_pullPower - vel * m_damping;
	rb->AddForce(accel);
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

	float radius = 1.f + gm->GetStat(StatType::BroomRadius);
	m_pushRadius = BASE_PUSH_RADIUS * radius;
	m_dribbleRadius = BASE_DRIBBLE_RADIUS * radius;

	m_pushPower = BASE_PUSH_POWER * (1.f + gm->GetStat(StatType::BroomPower));

	float pull = 1.f + gm->GetStat(StatType::BroomPower);
	m_pullPower = BASE_PULL_POWER * pull;
	m_damping = BASE_DAMPING * std::sqrt(pull);

	SetMode(m_mode);
}
