#include "pch.h"
#include "UpgradeScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "UpgradeData.h"
#include "UpgradeNode.h"
#include "UpgradeLinks.h"
#include "UpgradeHud.h"
#include "Button.h"

constexpr float SCROLL_RATIO = 0.65f;     // 화살표 한 번 = 화면 폭의 65%
constexpr float WHEEL_STEP = 80.f;        // 휠 한 칸
constexpr float VIEW_LERP = 10.f;         // 스무딩 속도
constexpr float ARROW_W = 44.f;
constexpr float ARROW_H = 80.f;
constexpr float BACK_W = 80.f;
constexpr float BACK_H = 26.f;

void UpgradeScene::Init()
{
	m_nodes.clear();
	m_viewX = 0.f;
	m_targetX = 0.f;

	CreateNodes();
	CreateFixedUI();
	UpdateView();
}

void UpgradeScene::OnRelease()
{
	m_nodes.clear();
	m_links = nullptr;
	m_hud = nullptr;
	m_leftButton = nullptr;
	m_rightButton = nullptr;
}

void UpgradeScene::CreateNodes()
{
	m_links = AddObject<UpgradeLinks>(Layer::BackGround);

	for (int id = 0; id < UpgradeData::GetNodeCount(); ++id)
	{
		UpgradeNode* node = AddObject<UpgradeNode>(Layer::Default);
		node->SetNodeId(id);
		node->SetOnClick([id]() { GET_SINGLE(GameManager)->TryBuy(id); });
		m_nodes.push_back(node);
	}
}

void UpgradeScene::CreateFixedUI()
{
	const float w = (float)WINDOW_WIDTH;
	const float margin = UpgradeData::SIDE_MARGIN;
	const float treeCenterY = (UpgradeData::TOP_BAR_H + WINDOW_HEIGHT - UpgradeData::BOTTOM_H) / 2.f;

	m_hud = AddObject<UpgradeHud>(Layer::UI);
	m_hud->SetZOrder(-1);   // 버튼보다 먼저(아래) 그림

	Button* back = AddObject<Button>(Layer::UI);
	back->SetPos({ 8.f + BACK_W / 2.f, UpgradeData::TOP_BAR_H / 2.f });
	back->SetSize({ BACK_W, BACK_H });
	back->SetText(L"뒤로");
	back->SetOnClick([]() { GET_SINGLE(SceneManager)->LoadScene(L"Title"); });

	const float step = w * SCROLL_RATIO;
	m_leftButton = AddObject<Button>(Layer::UI);
	m_leftButton->SetPos({ margin / 2.f, treeCenterY });
	m_leftButton->SetSize({ ARROW_W, ARROW_H });
	m_leftButton->SetText(L"◀");
	m_leftButton->SetOnClick([this, step]() { Scroll(-step); });

	m_rightButton = AddObject<Button>(Layer::UI);
	m_rightButton->SetPos({ w - margin / 2.f, treeCenterY });
	m_rightButton->SetSize({ ARROW_W, ARROW_H });
	m_rightButton->SetText(L"▶");
	m_rightButton->SetOnClick([this, step]() { Scroll(step); });
}

void UpgradeScene::OnUpdate()
{
	const float step = WINDOW_WIDTH * SCROLL_RATIO;
	if (GET_KEYDOWN(Key::A) || GET_KEYDOWN(Key::LEFT))
		Scroll(-step);
	if (GET_KEYDOWN(Key::D) || GET_KEYDOWN(Key::RIGHT))
		Scroll(step);
	float wheel = Input::GetWheel();
	if (wheel != 0.f)
		Scroll(-wheel * WHEEL_STEP);   // 휠 위 = 왼쪽
	if (GET_KEYDOWN(Key::ESC))
	{
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
		return;
	}

	m_viewX += (m_targetX - m_viewX) * std::min(1.f, VIEW_LERP * fDT);
	if (std::fabs(m_targetX - m_viewX) < 0.5f)
		m_viewX = m_targetX;

	UpdateView();
	UpdateHover();
}

void UpgradeScene::Scroll(float amount)
{
	m_targetX = std::clamp(m_targetX + amount, 0.f, GetMaxView());
}

float UpgradeScene::GetMaxView() const
{
	float contentRight = UpgradeData::GetContentRight() + UpgradeData::CONTENT_PAD;
	float viewRight = WINDOW_WIDTH - UpgradeData::SIDE_MARGIN;
	return std::max(0.f, contentRight - viewRight);
}

void UpgradeScene::UpdateView()
{
	// 노드는 월드 좌표 유지, 화면 좌표 = 월드 - viewX (Button::IsMouseOver 가 화면 좌표 기준)
	const Vec2 view{ m_viewX, 0.f };
	for (UpgradeNode* node : m_nodes)
		node->SetPos(node->GetWorldPos() - view);
	if (m_links != nullptr)
		m_links->SetViewX(m_viewX);

	// 끝에 닿으면 화살표 비활성
	if (m_leftButton != nullptr)
		m_leftButton->SetEnabled(m_targetX > 0.5f);
	if (m_rightButton != nullptr)
		m_rightButton->SetEnabled(m_targetX < GetMaxView() - 0.5f);
}

void UpgradeScene::UpdateHover()
{
	int hovered = -1;
	for (UpgradeNode* node : m_nodes)
	{
		if (node->IsHovered())
		{
			hovered = node->GetNodeId();
			break;
		}
	}
	if (m_hud != nullptr)
		m_hud->SetHoveredId(hovered);
}
