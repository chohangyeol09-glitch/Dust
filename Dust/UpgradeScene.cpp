#include "pch.h"
#include "UpgradeScene.h"
#include "UpgradeNode.h"
#include "UpgradeLink.h"
#include "UpgradeData.h"
#include "UIPanel.h"
#include "Button.h"
#include "GameManager.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "Background.h"

constexpr COLORREF PANEL_TEXT = RGB(246, 232, 200);
constexpr COLORREF PANEL_TEXT_SUB = RGB(232, 201, 138);
constexpr float TOP_BAR_H = 32.f;
constexpr float BOTTOM_BAR_H = 56.f;
constexpr float SIDE_MARGIN = 36.f;
constexpr float NODE_W = 104.f;
constexpr float NODE_H = 44.f;
constexpr float COL_GAP = 130.f;
constexpr float ROW_GAP = 56.f;
constexpr float FIRST_COL_X = SIDE_MARGIN + 20.f + NODE_W / 2.f;
constexpr float ROW0_Y = 140.f;
constexpr float CONTENT_PAD = 20.f;
constexpr float PAGE_RATIO = 0.65f; 
constexpr float SCROLL_LERP = 10.f;
constexpr float KEY_SCROLL_SPEED = 400.f;
constexpr float WHEEL_SCROLL_STEP = COL_GAP; 

void UpgradeScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_main.wav");
	m_nodes.clear();
	m_viewX = m_targetX = 0.f;

	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Upgrade");
	AddObject<UpgradeLink>(Layer::BackGround)->SetScene(this);

	int maxColumn = 0;
	for (int i = 0; i < UpgradeData::GetCount(); ++i)
	{
		const UpgradeNodeInfo& info = UpgradeData::GetInfo(i);
		Vec2 world{ FIRST_COL_X + info.column * COL_GAP, ROW0_Y + info.row * ROW_GAP };
		UpgradeNode* node = AddObject<UpgradeNode>(Layer::Default);
		node->SetSize({ NODE_W, NODE_H });
		node->Init(this, i, world);
		m_nodes.push_back(node);
		maxColumn = std::max(maxColumn, info.column);
	}

	float contentRight = FIRST_COL_X + maxColumn * COL_GAP + NODE_W / 2.f + CONTENT_PAD;
	m_maxViewX = std::max(0.f, contentRight - (WINDOW_WIDTH - SIDE_MARGIN));

	float midH = WINDOW_HEIGHT - TOP_BAR_H - BOTTOM_BAR_H;
	float midY = TOP_BAR_H + midH / 2.f;
	UIPanel::Create(this, { WINDOW_WIDTH / 2.f, TOP_BAR_H / 2.f }, { (float)WINDOW_WIDTH, TOP_BAR_H })->SetTexture(L"UI_Wood");
	UIPanel::Create(this, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT - BOTTOM_BAR_H / 2.f }, { (float)WINDOW_WIDTH, BOTTOM_BAR_H })->SetTexture(L"UI_Wood");
	UIPanel::Create(this, { SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN, midH })->SetTexture(L"UI_Wood");
	UIPanel::Create(this, { WINDOW_WIDTH - SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN, midH })->SetTexture(L"UI_Wood");
	
	Button::CreateBack(this, L"Lobby", TOP_BAR_H / 2.f);
	m_leftBtn = Button::Create(this, L"<", { SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(-WINDOW_WIDTH * PAGE_RATIO); });
	m_rightBtn = Button::Create(this, L">", { WINDOW_WIDTH - SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(WINDOW_WIDTH * PAGE_RATIO); });

	for (Button* arrow : { m_leftBtn, m_rightBtn })
	{
		arrow->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		arrow->SetDisabledTexture(L"Btn_Gray");
		arrow->SetNineSlice(4, 2);
		arrow->SetPressOffset(2.f);
		arrow->SetTextOffset({ 0.f, -1.f });
		arrow->SetTextColor(RGB(50, 50, 60));
		arrow->SetDisabledTextColor(RGB(80, 80, 84));
	}
}

void UpgradeScene::OnUpdate()
{
	if (GET_KEY(Key::A) || GET_KEY(Key::LEFT))
		Scroll(-KEY_SCROLL_SPEED * fDT);
	if (GET_KEY(Key::D) || GET_KEY(Key::RIGHT))
		Scroll(KEY_SCROLL_SPEED * fDT);
	int wheel = (int)Input::GetWheel();
	if (wheel != 0)
		Scroll(-wheel * WHEEL_SCROLL_STEP);

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Lobby");

	m_viewX += (m_targetX - m_viewX) * std::min(1.f, SCROLL_LERP * fDT);
	if (std::fabs(m_targetX - m_viewX) < 0.5f)
		m_viewX = m_targetX;

	m_leftBtn->SetEnabled(m_targetX > 0.f);
	m_rightBtn->SetEnabled(m_targetX < m_maxViewX);

	if (GET_CHEAT(Key::F5))
		GET_SINGLE(GameManager)->AddMoney(100);
}

void UpgradeScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, TOP_BAR_H / 2.f }, { 200.f, TOP_BAR_H }, L"강화", PANEL_TEXT);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 90.f, TOP_BAR_H / 2.f }, { 160.f, TOP_BAR_H },
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		PANEL_TEXT, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	UpgradeNode* hovered = FindHovered();
	if (hovered != nullptr)
		RenderNodeInfo(hdc, hovered->GetId());
	
}

void UpgradeScene::RenderNodeInfo(HDC hdc, int id)
{
	const UpgradeNodeInfo& info = UpgradeData::GetInfo(id);
	GameManager* gm = GET_SINGLE(GameManager);
	int level = gm->GetUpgradeLevel(id);

	wstring state;
	COLORREF stateColor = PANEL_TEXT_SUB;
	if (gm->IsUpgradeMaxed(id))
		state = L"최대 레벨";
	else if (!gm->IsUpgradeUnlocked(id))
	{
		state = L"잠김: 선행 노드 미구매";
		stateColor = RGB(170, 160, 150);
	}
	else if (gm->GetMoney() < gm->GetUpgradeCost(id))
	{
		state = std::format(L"가격 {}G", gm->GetUpgradeCost(id));
		stateColor = RGB(255, 120, 110);
	}
	else state = std::format(L"가격 {}G 클릭해서 구매", gm->GetUpgradeCost(id));

	UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
	Vec2 lineSize{ WINDOW_WIDTH - 24.f, 20.f };
	float top = WINDOW_HEIGHT - BOTTOM_BAR_H;
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, top + 16.f }, lineSize,
		std::format(L"{}  Lv {}/{}   {}", info.name, level, info.maxLevel, info.desc), PANEL_TEXT, format);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, top + 38.f }, lineSize, state, stateColor, format);
}

void UpgradeScene::OnRelease()
{
	m_nodes.clear();
	m_leftBtn = nullptr;
	m_rightBtn = nullptr;
}

bool UpgradeScene::IsInContent(Vec2 screen) const
{
	return screen.x >= SIDE_MARGIN && screen.x <= WINDOW_WIDTH - SIDE_MARGIN
		&& screen.y >= TOP_BAR_H && screen.y <= WINDOW_HEIGHT - BOTTOM_BAR_H;
}

UpgradeNode* UpgradeScene::GetNode(int id) const
{
	return m_nodes[id];
}

void UpgradeScene::Scroll(float delta)
{
	m_targetX = std::clamp(m_targetX + delta, 0.f, m_maxViewX);
}

UpgradeNode* UpgradeScene::FindHovered() const
{
	for (UpgradeNode* node : m_nodes)
		if (node->IsHovered())
			return node;
	return nullptr;
}