#include "pch.h"
#include "DustPan.h"
#include "BoxCollider.h"
#include "Collider.h"
#include "GameManager.h"
#include "Dust.h"
#include "CollisionManager.h"
#include "ResourceManager.h"

// DustPan.bmp(320x320) 기준 몸통 영역 비율
// 손잡이: y 40~143, 몸통: x 60~259, y 144~279 → 이미지 전체에 대한 비율로 저장
constexpr float BODY_W_RATIO = 200.f / 320.f;// 몸통 폭 / 이미지 폭
constexpr float BODY_H_RATIO = 136.f / 320.f;// 몸통 높이 / 이미지 높이
constexpr float BODY_OFFSET_Y_RATIO = (212.f - 160.f) / 320.f;// 몸통 중심(212)이 이미지 중심(160)보다 아래로 얼마나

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
	// 콜라이더를 몸통에만 맞춤 (크기가 업그레이드나 SetSize로 바뀌어도 따라가게 매번 갱신)
	m_collider->SetSize(GetBodySize());
	m_collider->SetOffset({ 0.f, GetSize().y * BODY_OFFSET_Y_RATIO });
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
		if (!dust->IsLocked())
		{
			dust->Lock(this);
			m_dusts.push_back(dust);
		}
	}
	else
		return;
}
void DustPan::Render(HDC hdc)
{
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(LTGRAY_BRUSH));
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(L"DustPan_m"), GetPos(), GetSize());

	float ratio = std::clamp(m_timer / m_interval, 0.f, 1.f);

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
	float scale = 1.f + GET_SINGLE(GameManager)->GetStat(StatType::DustPanSize);
	SetSize(m_size * scale);
	UpdateCollider();
}

void DustPan::Update()
{
	UpdateCollider();

	m_timer += fDT;
	if (m_timer >= m_interval)
	{
		m_timer = 0.f;
		CatchAllDust();
	}
}

void DustPan::CatchAllDust()
{
	for (Dust* dust : m_dusts)
	{
		dust->Catch();
	}
	m_dusts.clear();
}