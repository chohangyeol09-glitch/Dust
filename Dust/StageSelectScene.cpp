#include "pch.h"
#include "StageSelectScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "StageData.h"
#include "Button.h"
#include "Background.h"

constexpr float SIDE_MARGIN = 48.f;
constexpr float STAGE_BUTTON_SIZE = 64.f;
constexpr float STAGE_GAP = 110.f;   
constexpr float STAGE_BUTTON_Y = WINDOW_HEIGHT / 2.f + 10.f;
constexpr float SCROLL_LERP = 10.f;

void StageSelectScene::Init()
{
	m_stageBtns.clear();

	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_StageSelect");

	GameManager* gm = GET_SINGLE(GameManager);
	int lastUnlocked = 0;

	for (int i = 0; i < StageData::GetStageCount(); ++i)
	{
		Button* button = Button::Create(this, std::to_wstring(i + 1), { 0.f, STAGE_BUTTON_Y },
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
		m_stageBtns.push_back(button);
	}

	m_focus = lastUnlocked;
	m_viewX = m_targetX = FocusToViewX(m_focus);

	Button::Create(this, L"뒤로", { 40.f, 20.f }, { 64.f, 24.f },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Lobby"); });
	m_leftBtn = Button::Create(this, L"<", { SIDE_MARGIN / 2.f, STAGE_BUTTON_Y }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { MoveFocus(-1); });
	m_rightBtn = Button::Create(this, L">", { WINDOW_WIDTH - SIDE_MARGIN / 2.f, STAGE_BUTTON_Y }, { SIDE_MARGIN - 8.f, 48.f },
		[this]() { MoveFocus(1); });

	UpdateButtons();
}

void StageSelectScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Lobby");
	if (GET_KEYDOWN(Key::A) || GET_KEYDOWN(Key::LEFT))
		MoveFocus(-1);
	if (GET_KEYDOWN(Key::D) || GET_KEYDOWN(Key::RIGHT))
		MoveFocus(1);
	int wheel = (int)Input::GetWheel();
	if (wheel != 0)
		MoveFocus(-wheel);

	m_viewX += (m_targetX - m_viewX) * std::min(1.f, SCROLL_LERP * fDT);
	if (std::fabs(m_targetX - m_viewX) < 0.5f)
		m_viewX = m_targetX;

	UpdateButtons();
}

void StageSelectScene::UpdateButtons()
{
	for (int i = 0; i < (int)m_stageBtns.size(); ++i)
	{
		float x = i * STAGE_GAP - m_viewX;
		m_stageBtns[i]->SetPos({ x, STAGE_BUTTON_Y });
		m_stageBtns[i]->SetActive(x >= SIDE_MARGIN && x <= WINDOW_WIDTH - SIDE_MARGIN);
	}
	m_leftBtn->SetEnabled(m_focus > 0);
	m_rightBtn->SetEnabled(m_focus < (int)m_stageBtns.size() - 1);
}

void StageSelectScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, 60.f }, { (float)WINDOW_WIDTH, 30.f },
		L"스테이지 선택");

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



void StageSelectScene::MoveFocus(int delta)
{
	int last = (int)m_stageBtns.size() - 1;
	m_focus = std::clamp(m_focus + delta, 0, std::max(0, last));
	m_targetX = FocusToViewX(m_focus);
}

float StageSelectScene::FocusToViewX(int index)
{
	return index * STAGE_GAP - WINDOW_WIDTH / 2.f;
}