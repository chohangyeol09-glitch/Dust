#include "pch.h"
#include "UpgradeNode.h"
#include "UpgradeData.h"
#include "GameManager.h"

constexpr float TEXT_H = 18.f;
constexpr float TEXT_PAD = 6.f;
constexpr COLORREF COLOR_TEXT = RGB(0, 0, 0);
constexpr COLORREF COLOR_LOCKED_TEXT = RGB(110, 110, 110);
constexpr COLORREF COLOR_POOR = RGB(220, 0, 0);

void UpgradeNode::SetNodeId(int id)
{
	m_id = id;
	m_worldPos = UpgradeData::GetNodeWorldPos(id);
	SetPos(m_worldPos);
	SetSize({ UpgradeData::NODE_W, UpgradeData::NODE_H });
}

void UpgradeNode::Update()
{
	// 여백(화살표 영역)이나 위/아래 바 위에서는 클릭 안 되게
	if (!IsMouseInTreeArea())
		return;
	Button::Update();
}

bool UpgradeNode::IsMouseInTreeArea()
{
	Vec2 mouse = Input::GetMousePos();
	return mouse.x >= UpgradeData::SIDE_MARGIN
		&& mouse.x <= WINDOW_WIDTH - UpgradeData::SIDE_MARGIN
		&& mouse.y >= UpgradeData::TOP_BAR_H
		&& mouse.y <= WINDOW_HEIGHT - UpgradeData::BOTTOM_H;
}

bool UpgradeNode::IsHovered() const
{
	return IsMouseInTreeArea() && IsMouseOver();
}

void UpgradeNode::Render(HDC hdc)
{
	const UpgradeNodeInfo* info = UpgradeData::GetNode(m_id);
	if (info == nullptr)
		return;

	GameManager* gm = GET_SINGLE(GameManager);
	const int level = gm->GetUpgradeLevel(m_id);
	const bool unlocked = gm->IsUpgradeUnlocked(m_id);
	const bool maxed = gm->IsUpgradeMaxed(m_id);
	const bool canBuy = gm->CanBuy(m_id);
	const bool hover = IsHovered();

	BrushType brush = BrushType::White;
	PenType pen = hover ? PenType::ButtonHover : PenType::Black;
	COLORREF nameColor = COLOR_TEXT;
	COLORREF costColor = COLOR_TEXT;
	if (!unlocked)                       // 잠김: 연회색
	{
		brush = BrushType::ButtonLocked;
		nameColor = costColor = COLOR_LOCKED_TEXT;
	}
	else if (maxed)                      // 최대: 주황
		brush = BrushType::Orange;
	else if (!canBuy)                    // 열림 + 돈 부족: 흰색 + 빨간 가격
		costColor = COLOR_POOR;
	else if (hover)                      // 구매 가능 + 호버: 연주황
		brush = BrushType::ButtonHover;

	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	{
		GDISelector brushSel(hdc, brush);
		GDISelector penSel(hdc, pen);
		Utils::DrawRect(hdc, pos, size);
	}

	const float innerW = size.x - TEXT_PAD * 2.f;
	const Vec2 namePos{ pos.x, pos.y - TEXT_H / 2.f };
	const Vec2 infoPos{ pos.x, pos.y + TEXT_H / 2.f };
	Utils::DrawTextColorBox(hdc, namePos, { innerW, TEXT_H }, info->name, nameColor);

	if (maxed)
	{
		Utils::DrawTextColorBox(hdc, infoPos, { innerW, TEXT_H }, L"MAX", nameColor);
		return;
	}
	Utils::DrawTextColorBox(hdc, infoPos, { innerW, TEXT_H },
		std::format(L"Lv {}/{}", level, info->maxLevel), nameColor,
		DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	Utils::DrawTextColorBox(hdc, infoPos, { innerW, TEXT_H },
		std::format(L"{}G", info->cost), costColor,
		DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}
