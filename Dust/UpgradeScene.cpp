#include "pch.h"
#include "UpgradeScene.h"
#include "UpgradeNode.h"
#include "UpgradeLink.h"
#include "UpgradeData.h"
#include "UIPanel.h"
#include "Button.h"
#include "GameManager.h"
#include "SceneManager.h"

constexpr float TOP_BAR_H = 32.f;
constexpr float BOTTOM_BAR_H = 56.f;
constexpr float SIDE_MARGIN = 36.f;
constexpr float NODE_W = 104.f;
constexpr float NODE_H = 36.f;
constexpr float COL_GAP = 130.f;
constexpr float ROW_GAP = 56.f;
constexpr float FIRST_COL_X = SIDE_MARGIN + 20.f + NODE_W / 2.f;
constexpr float ROW0_Y = 140.f;
constexpr float CONTENT_PAD = 20.f;
constexpr float PAGE_RATIO = 0.65f; 
constexpr float SCROLL_LERP = 10.f;
constexpr float KEY_SCROLL_SPEED = 400.f;

static UIPanel* AddPanel(Scene* scene, Vec2 pos, Vec2 size)
{
	UIPanel* panel = scene->AddObject<UIPanel>(Layer::UI);
	panel->SetPos(pos);
	panel->SetSize(size);
	panel->SetZOrder(0);
	return panel;
}

static Button* AddButton(Scene* scene, const wstring& text, Vec2 pos, Vec2 size, std::function<void()> onClick)
{
	Button* button = scene->AddObject<Button>(Layer::UI);
	button->SetPos(pos);
	button->SetSize(size);
	button->SetText(text);
	button->SetOnClick(std::move(onClick));
	button->SetZOrder(1);
	return button;
}

void UpgradeScene::Init()
{
	m_nodes.clear();
	m_viewX = m_targetX = 0.f;

	AddObject<UpgradeLink>(Layer::BackGround)->SetScene(this);

	int maxColumn = 0;
	int count = UpgradeData::GetCount();
	for (int i = 0; i < count; ++i)
	{
		const UpgradeNodeInfo& info = UpgradeData::GetUpgradeInfo(i);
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
	AddPanel(this, { WINDOW_WIDTH / 2.f, TOP_BAR_H / 2.f }, { (float)WINDOW_WIDTH, TOP_BAR_H });
	AddPanel(this, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT - BOTTOM_BAR_H / 2.f }, { (float)WINDOW_WIDTH, BOTTOM_BAR_H });
	AddPanel(this, { SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN, midH });
	AddPanel(this, { WINDOW_WIDTH - SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN, midH });
	
	AddButton(this, L"뒤로", { 40.f, TOP_BAR_H / 2.f }, { 64.f, 24.f },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Title"); });
	m_leftBtn = AddButton(this, L"<", { SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(-WINDOW_WIDTH * PAGE_RATIO); });
	m_rightBtn = AddButton(this, L">", { WINDOW_WIDTH - SIDE_MARGIN / 2.f, midY }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(WINDOW_WIDTH * PAGE_RATIO); });
}

void UpgradeScene::OnUpdate()
{
	if (GET_KEY(Key::A) || GET_KEY(Key::LEFT))
		Scroll(-KEY_SCROLL_SPEED * fDT);
	if (GET_KEY(Key::D) || GET_KEY(Key::RIGHT))
		Scroll(KEY_SCROLL_SPEED * fDT);
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");

	m_viewX += (m_targetX - m_viewX) * std::min(1.f, SCROLL_LERP * fDT);
	if (std::fabs(m_targetX - m_viewX) < 0.5f)
		m_viewX = m_targetX;

	m_leftBtn->SetEnabled(m_targetX > 0.f);
	m_rightBtn->SetEnabled(m_targetX < m_maxViewX);

	if (GET_KEYDOWN(Key::F5))
		GET_SINGLE(GameManager)->AddMoney(100);
}

void UpgradeScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, TOP_BAR_H / 2.f }, { 200.f, TOP_BAR_H }, L"강화");
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 90.f, TOP_BAR_H / 2.f }, { 160.f, TOP_BAR_H },
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	UpgradeNode* hovered = FindHovered();
	if (hovered != nullptr)
		RenderNodeInfo(hdc, hovered->GetId());
	
}

void UpgradeScene::RenderNodeInfo(HDC hdc, int id)
{
	const UpgradeNodeInfo& info = UpgradeData::GetUpgradeInfo(id);
	GameManager* gm = GET_SINGLE(GameManager);
	int level = gm->GetUpgradeLevel(id);

	wstring state;
	COLORREF stateColor = RGB(0, 0, 0);
	if (gm->IsUpgradeMaxed(id))
		state = L"최대 레벨";
	else if (!gm->IsUpgradeUnlocked(id))
	{
		state = L"잠김: 선행 노드 미구매";
		stateColor = RGB(110, 110, 110);
	}
	else if (gm->GetMoney() < info.cost)
	{
		state = std::format(L"가격 {}G", info.cost);
		stateColor = RGB(220, 30, 30);
	}
	else state = std::format(L"가격 {}G 클릭해서 구매", info.cost);

	UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
	Vec2 lineSize{ WINDOW_WIDTH - 24.f, 20.f };
	float top = WINDOW_HEIGHT - BOTTOM_BAR_H;
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, top + 16.f }, lineSize,
		std::format(L"{}  Lv {}/{}   {}", info.name, level, info.maxLevel, info.desc), RGB(0, 0, 0), format);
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
	if (id < 0 || id >= (int)m_nodes.size())
	{
		return nullptr;
	}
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