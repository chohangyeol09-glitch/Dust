#include "pch.h"
#include "StageSelectScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "StageData.h"
#include "Button.h"
#include "Background.h"

constexpr int   STAGES_PER_PAGE = 5;
constexpr float SIDE_MARGIN = 48.f;
constexpr float PAGE_W = WINDOW_WIDTH - SIDE_MARGIN * 2.f;
constexpr float STAGE_BUTTON_SIZE = 64.f;
constexpr float STAGE_BUTTON_Y = WINDOW_HEIGHT / 2.f + 10.f;
constexpr float SCROLL_LERP = 10.f;

void StageSelectScene::Init()
{
	m_stageBtns.clear();

	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_StageSelect");

	GameManager* gm = GET_SINGLE(GameManager);
	int stageCount = StageData::GetStageCount();
	const float slotGap = PAGE_W / STAGES_PER_PAGE;
	int lastUnlocked = 0;

	for (int i = 0; i < stageCount; ++i)
	{
		int page = i / STAGES_PER_PAGE;
		int slot = i % STAGES_PER_PAGE;
		int countOnPage = std::min(STAGES_PER_PAGE, stageCount - page * STAGES_PER_PAGE);
		float pageCenterX = SIDE_MARGIN + page * PAGE_W + PAGE_W / 2.f;
		float worldX = pageCenterX + (slot - (countOnPage - 1) / 2.f) * slotGap;

		Button* button = Button::Create(this, std::to_wstring(i + 1), { worldX, STAGE_BUTTON_Y },
			{ STAGE_BUTTON_SIZE, STAGE_BUTTON_SIZE },
			[i]()
			{
				GET_SINGLE(GameManager)->StartRun(i);
				GET_SINGLE(SceneManager)->LoadScene(L"Game");
			});

		bool unlocked = gm->IsStageUnlocked(i);
		button->SetEnabled(unlocked);
		if (unlocked)
			lastUnlocked = i;
		m_stageBtns.push_back({ button, worldX });
	}

	m_pageCount = std::max(1, (stageCount + STAGES_PER_PAGE - 1) / STAGES_PER_PAGE);
	m_maxViewX = (m_pageCount - 1) * PAGE_W;

	m_viewX = m_targetX = (lastUnlocked / STAGES_PER_PAGE) * PAGE_W;

	Button::Create(this, L"뒤로", { 40.f, 20.f }, { 64.f, 24.f },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Lobby"); });
	m_leftBtn = Button::Create(this, L"<", { SIDE_MARGIN / 2.f, STAGE_BUTTON_Y }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(-PAGE_W); });
	m_rightBtn = Button::Create(this, L">", { WINDOW_WIDTH - SIDE_MARGIN / 2.f, STAGE_BUTTON_Y }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { Scroll(PAGE_W); });

	UpdateButtons();
}

void StageSelectScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Lobby");
	if (GET_KEYDOWN(Key::A) || GET_KEYDOWN(Key::LEFT))
		Scroll(-PAGE_W);
	if (GET_KEYDOWN(Key::D) || GET_KEYDOWN(Key::RIGHT))
		Scroll(PAGE_W);

	m_viewX += (m_targetX - m_viewX) * std::min(1.f, SCROLL_LERP * fDT);
	if (std::fabs(m_targetX - m_viewX) < 0.5f)
		m_viewX = m_targetX;

	UpdateButtons();
}

void StageSelectScene::UpdateButtons()
{
	for (auto& [button, worldX] : m_stageBtns)
	{
		float x = worldX - m_viewX;
		button->SetPos({ x, STAGE_BUTTON_Y });
		button->SetActive(x >= SIDE_MARGIN && x <= WINDOW_WIDTH - SIDE_MARGIN);
	}
	m_leftBtn->SetEnabled(m_targetX > 0.f);
	m_rightBtn->SetEnabled(m_targetX < m_maxViewX);
}

void StageSelectScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, 60.f }, { (float)WINDOW_WIDTH, 30.f },
		L"스테이지 선택");

	int curPage = (int)std::round(m_targetX / PAGE_W) + 1;
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, STAGE_BUTTON_Y + 70.f }, { 100.f, 24.f },
		std::format(L"{} / {}", curPage, m_pageCount));

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 90.f, 20.f }, { 160.f, 24.f },
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}

void StageSelectScene::OnRelease()
{
	m_stageBtns.clear();
	m_leftBtn = nullptr;
	m_rightBtn = nullptr;
}

void StageSelectScene::Scroll(float delta)
{
	m_targetX = std::clamp(m_targetX + delta, 0.f, m_maxViewX);
}