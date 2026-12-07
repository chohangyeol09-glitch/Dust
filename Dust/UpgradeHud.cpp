#include "pch.h"
#include "UpgradeHud.h"
#include "UpgradeData.h"
#include "GameManager.h"

constexpr float LINE_H = 18.f;
constexpr float TEXT_PAD = 12.f;
constexpr COLORREF COLOR_TEXT = RGB(0, 0, 0);
constexpr COLORREF COLOR_SUB = RGB(90, 90, 90);
constexpr COLORREF COLOR_POOR = RGB(220, 0, 0);

void UpgradeHud::Render(HDC hdc)
{
	const float w = (float)WINDOW_WIDTH;
	const float h = (float)WINDOW_HEIGHT;
	const float margin = UpgradeData::SIDE_MARGIN;
	const float topH = UpgradeData::TOP_BAR_H;
	const float bottomH = UpgradeData::BOTTOM_H;

	const Vec2 topCenter{ w / 2.f, topH / 2.f };
	const Vec2 topSize{ w, topH };
	const Vec2 bottomCenter{ w / 2.f, h - bottomH / 2.f };
	const Vec2 bottomSize{ w, bottomH };
	{
		GDISelector brush(hdc, BrushType::Button);
		GDISelector pen(hdc, PenType::Black);
		// 좌우 여백 (여기 들어간 노드는 가려지고 클릭도 안 됨)
		Utils::DrawRect(hdc, { margin / 2.f, h / 2.f }, { margin, h });
		Utils::DrawRect(hdc, { w - margin / 2.f, h / 2.f }, { margin, h });
		Utils::DrawRect(hdc, topCenter, topSize);
		Utils::DrawRect(hdc, bottomCenter, bottomSize);
	}

	// 위 바: 제목 + 골드
	Utils::DrawTextColorBox(hdc, topCenter, topSize, L"강화");
	Utils::DrawTextColorBox(hdc, topCenter, { w - TEXT_PAD * 2.f, topH },
		std::format(L"골드: {}", GET_SINGLE(GameManager)->GetMoney()), COLOR_TEXT,
		DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	RenderInfo(hdc, bottomCenter, bottomSize);
}

void UpgradeHud::RenderInfo(HDC hdc, Vec2 center, Vec2 size)
{
	const float innerW = size.x - TEXT_PAD * 2.f;
	const UINT left = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
	const UINT right = DT_RIGHT | DT_VCENTER | DT_SINGLELINE;
	const Vec2 line1{ center.x, center.y - LINE_H / 2.f - 2.f };
	const Vec2 line2{ center.x, center.y + LINE_H / 2.f + 2.f };

	const UpgradeNodeInfo* info = UpgradeData::GetNode(m_hoveredId);
	if (info == nullptr)
	{
		Utils::DrawTextColorBox(hdc, center, { innerW, LINE_H },
			L"노드에 마우스를 올리면 정보가 보입니다  (◀ ▶ / A D / 휠로 이동)", COLOR_SUB);
		return;
	}

	GameManager* gm = GET_SINGLE(GameManager);
	const int level = gm->GetUpgradeLevel(m_hoveredId);

	// 1줄: 이름, 레벨 | 비용 상태
	Utils::DrawTextColorBox(hdc, line1, { innerW, LINE_H },
		std::format(L"{}   Lv {}/{}", info->name, level, info->maxLevel), COLOR_TEXT, left);

	wstring costText;
	COLORREF costColor = COLOR_TEXT;
	if (gm->IsUpgradeMaxed(m_hoveredId))
		costText = L"최대 레벨";
	else if (!gm->IsUpgradeUnlocked(m_hoveredId))
	{
		costText = std::format(L"잠김 (선행 강화 필요)  비용 {}G", info->cost);
		costColor = COLOR_SUB;
	}
	else
	{
		costText = std::format(L"비용 {}G", info->cost);
		if (!gm->CanBuy(m_hoveredId))
			costColor = COLOR_POOR;
	}
	Utils::DrawTextColorBox(hdc, line1, { innerW, LINE_H }, costText, costColor, right);

	// 2줄: 레벨당 효과 / 현재 누적
	wstring effect = std::format(L"레벨당 {}   (현재 {})",
		UpgradeData::GetStatText(info->stat, info->valuePerLevel),
		UpgradeData::GetStatText(info->stat, info->valuePerLevel * level));
	Utils::DrawTextColorBox(hdc, line2, { innerW, LINE_H }, effect, COLOR_SUB, left);
}
