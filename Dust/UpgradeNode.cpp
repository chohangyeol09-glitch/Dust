#include "pch.h"
#include "UpgradeNode.h"
#include "UpgradeScene.h"
#include "UpgradeData.h"
#include "GameManager.h"
#include "SoundManager.h"
#include "ResourceManager.h"
 
constexpr int SKIN_SCALE = 3;
constexpr float SKIN_TOP = 2.f * SKIN_SCALE;
constexpr float SKIN_BOTTOM = 3.f * SKIN_SCALE;
constexpr float LINE_H = 13.f;

bool IsUnlockNode(const UpgradeNodeInfo& info);

void UpgradeNode::Init(UpgradeScene* scene, int id, Vec2 worldPos)
{
	m_scene = scene;
	m_id = id;
	m_worldPos = worldPos;
	SetPos(m_scene->WorldToScreen(m_worldPos));
	SetNineSlice(4, SKIN_SCALE);
	SetPressOffset((float)SKIN_SCALE);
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

	bool active = unlocked && !maxed;
	bool pressed = active && hover && GET_KEY(Key::LBUTTON);

	wstring skin;
	COLORREF nameColor;
	if (!unlocked)
	{
		skin = L"Btn_Gray";
		nameColor = RGB(80, 80, 84);
	}
	else if (maxed)
	{
		skin = L"Btn_Green";
		nameColor = RGB(38, 74, 32);
	}
	else if (IsUnlockNode(info))
	{
		skin = L"Btn_Orange";
		nameColor = RGB(102, 52, 12);
	}
	else
	{
		skin = L"Btn_Blue";
		nameColor = RGB(22, 50, 92);
	}

	if (pressed)
		skin += L"_Pressed";
	else if (hover && active)
		skin += L"_Hover";

	COLORREF infoColor = nameColor;
	wstring infoText;
	if (maxed)
		infoText = std::format(L"Lv {}/{} MAX", level, info.maxLevel);
	else
	{
		infoText = std::format(L"Lv {}/{}  {}G", level, info.maxLevel, GET_SINGLE(GameManager)->GetUpgradeCost(m_id));
		if (unlocked && !canBuy)
			infoColor = RGB(170, 0, 0);  
	}

	Vec2 pos = GetPos();
	Vec2 size = GetSize();	
	DrawSkin(hdc, GET_SINGLE(ResourceManager)->GetTexture(skin), pos);

	float faceTop = pos.y - size.y * 0.5f + SKIN_TOP;
	float faceBottom = pos.y + size.y * 0.5f - SKIN_BOTTOM;
	float centerY = (faceTop + faceBottom) * 0.5f + (pressed ? (float)SKIN_SCALE : 0.f);
	Vec2 lineSize{ size.x, LINE_H };
	UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP;
	Utils::DrawTextColorBox(hdc, { pos.x, centerY - LINE_H * 0.5f }, lineSize, info.name, nameColor, format);
	Utils::DrawTextColorBox(hdc, { pos.x, centerY + LINE_H * 0.5f }, lineSize, infoText, infoColor, format);
}

bool IsUnlockNode(const UpgradeNodeInfo& info)
{
	return info.maxLevel == 1;
}