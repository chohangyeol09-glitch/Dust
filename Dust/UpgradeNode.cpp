#include "pch.h"
#include "UpgradeNode.h"
#include "UpgradeScene.h"
#include "UpgradeData.h"
#include "GameManager.h"
#include "SoundManager.h"

void UpgradeNode::Init(UpgradeScene* scene, int id, Vec2 worldPos)
{
	m_scene = scene;
	m_id = id;
	m_worldPos = worldPos;
	SetPos(m_scene->WorldToScreen(m_worldPos));
	SetClickSound("");
	SetOnClick([id]()
	{
		GameManager* gm = GET_SINGLE(GameManager);
		if (gm->TryBuy(id))
			GET_SINGLE(SoundManager)->Play("node_buy");
		else
			GET_SINGLE(SoundManager)->Play("click");
	});
}

void UpgradeNode::Update()
{
	SetPos(m_scene->WorldToScreen(m_worldPos));
	SetEnabled(m_scene->IsInContent(Input::GetMousePos()));
	Button::Update();
}

bool UpgradeNode::IsHovered() const
{
	return m_scene->IsInContent(Input::GetMousePos()) && IsMouseOver();
}

void UpgradeNode::Render(HDC hdc)
{
	const UpgradeNodeInfo& info = UpgradeData::GetInfo(m_id);
	GameManager* gm = GET_SINGLE(GameManager);
	int level = gm->GetUpgradeLevel(m_id);
	bool unlocked = gm->IsUpgradeUnlocked(m_id);
	bool maxed = gm->IsUpgradeMaxed(m_id);
	bool canBuy = gm->CanBuy(m_id);
	bool hover = IsHovered();

	BrushType brushType = BrushType::White;
	if (maxed)
		brushType = BrushType::Orange;
	else if (!unlocked)
		brushType = BrushType::LightGray;
	else if (canBuy && hover)
		brushType = BrushType::LightOrange;

	COLORREF nameColor = unlocked ? RGB(0, 0, 0) : RGB(110, 110, 110);
	COLORREF infoColor = nameColor;
	wstring infoText;
	if (maxed)
		infoText = std::format(L"Lv {}/{} MAX", level, info.maxLevel);
	else
	{
		infoText = std::format(L"Lv {}/{}  {}G", level, info.maxLevel, info.cost);
		if (unlocked && !canBuy)
			infoColor = RGB(220, 30, 30);
	}

	GDISelector brush(hdc, brushType);
	GDISelector pen(hdc, hover ? PenType::ButtonHover : PenType::Black);
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	Vec2 lineSize{ size.x, size.y * 0.5f };
	Utils::DrawRect(hdc, pos, size);
	Utils::DrawTextColorBox(hdc, pos - Vec2{ 0.f, size.y * 0.25f }, lineSize, info.name, nameColor);
	Utils::DrawTextColorBox(hdc, pos + Vec2{ 0.f, size.y * 0.25f }, lineSize, infoText, infoColor);
}