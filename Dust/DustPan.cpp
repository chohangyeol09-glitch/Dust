#include "pch.h"
#include "DustPan.h"
#include "BoxCollider.h"
#include "Collider.h"
#include "GameManager.h"
#include "Dust.h"
#include "CollisionManager.h"
#include "ResourceManager.h"
#include "PopupText.h"
#include "ScreenShake.h"
#include "Rigidbody.h"
#include "SoundManager.h"

// DustPan 이미지 기준 몸통 영역 비율
constexpr float BODY_W_RATIO = 200.f / 320.f;//몸통 폭 / 이미지 폭
constexpr float BODY_H_RATIO = 136.f / 320.f;//몸통 높이 / 이미지 높이
constexpr float BODY_OFFSET_Y_RATIO = (212.f - 160.f) / 320.f;// 몸통 중심(212)이 이미지 중심(160)보다 아래로 얼마나

constexpr float BONUS_PER_DUST = 0.2f;//먼지 한개당 추가 +20%
constexpr float BONUS_MAX = 1.0f;//최대 보너스
constexpr float BASE_MOVE_INTERVAL = 9.f;//쓰레받기 이동 쿨타임
constexpr float POPUP_STAGGER = 0.05f;//점수 텍스트 사이 간격
constexpr int CATCH_MANY_COUNT = 5;//한 번에 이만큼 이상 잡으면 후두둑 소리

constexpr float MAGNET_BASE_RADIUS = 80.f;
constexpr float MAGNET_POWER = 150.f;

DustPan::DustPan()
{
	m_collider = AddComponent<BoxCollider>();
	m_collider->SetTrigger(true);
}

Vec2 DustPan::GetBodySize() const
{
	return { GetSize().x * BODY_W_RATIO, GetSize().y * BODY_H_RATIO };
}

Vec2 DustPan::GetBodyCenter() const
{
	return GetPos() + Vec2{ 0.f, GetSize().y * BODY_OFFSET_Y_RATIO };
}

void DustPan::UpdateCollider()
{
	m_collider->SetSize(GetBodySize());
	m_collider->SetOffset({ 0.f, GetSize().y * BODY_OFFSET_Y_RATIO });
}

void DustPan::PullDust()
{
	Vec2 center = GetBodyCenter();
	for (Dust* dust : Dust::GetAll())
	{
		if (dust->IsDead() || dust->IsLocked() || dust->IsTrapped())
			continue;

		Vec2 toPan = center - dust->GetPos();
		float dist = toPan.Length();
		if (dist > m_magnetRadius || dist < 0.001f)
			continue;

		Rigidbody* rb = dust->GetComponent<Rigidbody>();
		if (rb == nullptr)
			continue;

		float t = 1.f - dist / m_magnetRadius;
		float power = MAGNET_POWER * GET_SINGLE(GameManager)->GetWorldScale() * (0.5f + 0.5f * t);
		rb->AddForce(toPan / dist * power * rb->GetMass());
	}
}

void DustPan::OnCollisionStay(Collider* other)
{
	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr)
		return;

	Vec2 diff = dust->GetPos() - GetBodyCenter();
	Vec2 half = GetBodySize() / 2;
	if (std::abs(diff.x) < half.x && std::abs(diff.y) < half.y)
	{
		if (!dust->IsLocked() && !dust->IsTrapped())
		{
			dust->Lock(this);
		}
	}
	else
		return;
}

void DustPan::FixedUpdate(float dt)
{
	if (m_magnet)
		PullDust();
}

void DustPan::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(L"DustPan_m"), GetPos(), GetSize());

	float ratio = std::clamp(m_catchTimer / m_catchInterval, 0.f, 1.f);

	Vec2 barSize = { GetSize().x - 8.f, 6.f };
	Vec2 barPos = GetPos() + Vec2{ 0.f, GetSize().y / 2.f + 8.f };

	GDISelector brush(hdc, BrushType::Gray);
	Utils::DrawRect(hdc, barPos, barSize);

	if (ratio > 0.f)
	{
		float fillW = barSize.x * ratio;
		float left = barPos.x - barSize.x / 2.f;
		Vec2 fillPos = { left + fillW / 2.f, barPos.y };
		GDISelector brush(hdc, BrushType::Orange);
		Utils::DrawRect(hdc, fillPos, { fillW, barSize.y });
	}
}

Vec2 DustPan::GetInside(Vec2 pos, float radius) const
{
	Vec2 center = GetBodyCenter();
	Vec2 half = GetBodySize() / 2.f;

	float innerX = std::max(half.x - radius, 0.f);
	float innerY = std::max(half.y - radius, 0.f);

	return Vec2{
		std::clamp(pos.x, center.x - innerX, center.x + innerX),
		std::clamp(pos.y, center.y - innerY, center.y + innerY)
	};
}

void DustPan::RefreshStats()
{
	GameManager* gm = GET_SINGLE(GameManager);
	float scale = 1.f + gm->GetStat(StatType::DustPanSize);
	float world = gm->GetWorldScale();
	SetSize(m_size * (scale * world));
	UpdateCollider();

	m_moveInterval = BASE_MOVE_INTERVAL * std::max(1.f + gm->GetStat(StatType::DustPanSpeed), 0.2f);

	m_magnet = gm->HasUpgrade(StatType::MagnetDustPan);
	m_magnetRadius = MAGNET_BASE_RADIUS * world * (1.f + gm->GetStat(StatType::MagnetRadius));
}

void DustPan::Update()
{
	UpdateCollider();
	m_catchTimer += fDT;
	m_moveTimer += fDT;

	if (m_moveTimer >= m_moveInterval && Time::GetScale() > 0.f)
	{
		if (GET_KEYDOWN(Key::RBUTTON))
		{
			m_moveTimer = 0.f;
			SetPos(Input::GetMousePos());
		}
	}
	if (m_catchTimer >= m_catchInterval)
	{
		m_catchTimer = 0.f;
		CatchAllDust();
	}
}

void DustPan::CatchAllDust()
{
	int count = 0;
	int total = 0;
	int baseTotal = 0;

	for (Dust* dust : Dust::GetAll())
	{
		if (!dust->IsLocked() || dust->IsDead())
			continue;

		Vec2 pos = dust->GetPos();
		int score = dust->Catch();
		total += score;
		baseTotal += dust->GetBaseScore();

		PopupText::Spawn(pos, L"+" + std::to_wstring(score), RGB(255, 220, 80), count * POPUP_STAGGER);
		++count;
	}
	if (count == 0)
		return;

	GET_SINGLE(SoundManager)->Play(count >= CATCH_MANY_COUNT ? "pan_catch_many" : "pan_catch");

	float rate = std::min(BONUS_PER_DUST * (count - 1), BONUS_MAX);
	int bonus = (int)(total * rate);
	if (bonus > 0)
	{
		GameManager* gm = GET_SINGLE(GameManager);
		gm->AddScore(bonus);
		gm->EarnMoney((int)(baseTotal * rate));
		PopupText::Spawn(GetBodyCenter() + Vec2{ 0.f, -20.f },
			L"BONUS +" + std::to_wstring(bonus), RGB(255, 90, 60),
			count * POPUP_STAGGER + 0.1f, true);
	}

	ScreenShake::Add(std::min(1.f + count * 0.5f, 6.f), 0.25f);
}