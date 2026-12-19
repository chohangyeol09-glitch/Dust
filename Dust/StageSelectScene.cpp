#include "pch.h"
#include "StageSelectScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "StageData.h"
#include "Button.h"
#include "Background.h"
#include "SoundManager.h"
#include "Sprite.h"

constexpr float SIDE_MARGIN = 48.f;
constexpr float ARROW_X = 52.f;		// 화살표 버튼: 종이(x 28~) 안쪽
constexpr float ARROW_W = 28.f;		// 강화 씬 화살표(36 - 8)와 같은 넓이
constexpr float STAGE_BUTTON_SIZE = 40.f;
constexpr float DOOR_W = 64.f;
constexpr float DOOR_H = 96.f;
constexpr float DOOR_OFFSET_Y = 19.f;
constexpr float STAGE_GAP = 110.f;
constexpr float STAGE_BUTTON_Y = WINDOW_HEIGHT / 2.f + 10.f;
constexpr float SCROLL_LERP = 10.f;
constexpr float ENDLESS_BUTTON_W = 240.f;
constexpr float ENDLESS_BUTTON_H = 36.f;
constexpr float ENDLESS_BUTTON_Y = WINDOW_HEIGHT - 58.f;

void StageSelectScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_main.wav");
	m_stageBtns.clear();
	m_doors.clear();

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

		button->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		button->SetDisabledTexture(L"Btn_Gray");
		button->SetNineSlice(4, 2);
		button->SetPressOffset(2.f);
		button->SetTextOffset({ 0.f, -1.f });
		button->SetTextColor(RGB(50, 50, 60));
		button->SetDisabledTextColor(RGB(80, 80, 84));

		bool unlocked = gm->IsStageUnlocked(i);
		button->SetEnabled(unlocked);
		if (unlocked)
			lastUnlocked = i;
		m_stageBtns.push_back(button);

		Sprite* door = AddObject<Sprite>(Layer::Default);
		door->SetTexture(unlocked ? L"StageDoor" : L"StageDoor_Locked");
		door->SetSize({ DOOR_W, DOOR_H });
		m_doors.push_back(door);
	}

	m_focus = lastUnlocked;
	m_viewX = m_targetX = FocusToViewX(m_focus);

	Button::CreateBack(this, L"Lobby")->SetPos({ 66.f, 46.f });	// 종이 안 왼쪽 위
	m_leftBtn = Button::Create(this, L"<", { ARROW_X, STAGE_BUTTON_Y }, { ARROW_W, 48.f },
		[this]() { MoveFocus(-1); });
	m_rightBtn = Button::Create(this, L">", { WINDOW_WIDTH - ARROW_X, STAGE_BUTTON_Y }, { ARROW_W, 48.f },
		[this]() { MoveFocus(1); });

	wstring endlessText = std::format(L"무한 모드 (스테이지 {} 클리어)", StageData::GetStageCount());
	if (gm->IsEndlessUnlocked())
		endlessText = (gm->GetEndlessBest() > 0)
			? std::format(L"무한 모드 (최고 {}라운드)", gm->GetEndlessBest()) : L"무한 모드";
	Button* endlessBtn = Button::Create(this, endlessText, { WINDOW_WIDTH / 2.f, ENDLESS_BUTTON_Y },
		{ ENDLESS_BUTTON_W, ENDLESS_BUTTON_H },
		[]()
		{
			GET_SINGLE(GameManager)->StartRun(GameManager::ENDLESS_STAGE_INDEX);
			GET_SINGLE(SceneManager)->LoadScene(L"Game");
		});
	endlessBtn->SetEnabled(gm->IsEndlessUnlocked());

	for (Button* arrow : { m_leftBtn, m_rightBtn, endlessBtn })
	{
		arrow->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		arrow->SetDisabledTexture(L"Btn_Gray");
		arrow->SetNineSlice(4, 2);
		arrow->SetPressOffset(2.f);
		arrow->SetTextOffset({ 0.f, -1.f });
		arrow->SetTextColor(RGB(50, 50, 60));
		arrow->SetDisabledTextColor(RGB(80, 80, 84));
	}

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
		bool visible = x >= SIDE_MARGIN && x <= WINDOW_WIDTH - SIDE_MARGIN;
		m_stageBtns[i]->SetPos({ x, STAGE_BUTTON_Y });
		m_stageBtns[i]->SetActive(visible);
		m_doors[i]->SetPos({ x, STAGE_BUTTON_Y + DOOR_OFFSET_Y });
		m_doors[i]->SetActive(visible);
	}
	m_leftBtn->SetEnabled(m_focus > 0);
	m_rightBtn->SetEnabled(m_focus < (int)m_stageBtns.size() - 1);
}

void StageSelectScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, 60.f }, { (float)WINDOW_WIDTH, 30.f },
		L"스테이지 선택");

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 120.f, 46.f }, { 160.f, 24.f },	// 종이 안 오른쪽 위 (뒤로 버튼과 같은 높이)
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}

void StageSelectScene::OnRelease()
{
	m_stageBtns.clear();
	m_doors.clear();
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