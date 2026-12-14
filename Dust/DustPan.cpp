#include "pch.h"
#include "DustPan.h"
#include "BoxCollider.h"
#include "Collider.h"
#include "GameManager.h"
#include "Dust.h"
#include "CollisionManager.h"

DustPan::DustPan()
{
	AddComponent<BoxCollider>()->SetTrigger(true);
}

void DustPan::OnCollisionStay(Collider* other)
{
	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr)
		return;

	Vec2 diff = dust->GetPos() - GetPos();
	Vec2 half = GetSize() / 2;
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
	Utils::DrawRect(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);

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
	Vec2 center = GetPos();
	Vec2 half = GetSize() / 2.f;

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
}

void DustPan::Update()
{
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