#include "pch.h"
#include "LobbyScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "Button.h"
#include "Background.h"
#include "SoundManager.h"

constexpr float MENU_BUTTON_W = 160.f;
constexpr float MENU_BUTTON_H = 36.f;
constexpr float MENU_BUTTON_GAP = 48.f;	// 공책 줄 간격(24) x 2
constexpr float MENU_X = 386.f + MENU_BUTTON_W / 2.f;	// 오른쪽 종이의 빨간 줄(x 374) 바로 옆
constexpr float MENU_TOP_Y = 88.f;	// 왼쪽 글씨 첫 줄과 같은 높이에서 시작

void LobbyScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_main.wav");
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Lobby");

	Button* stageBtn = Button::Create(this, L"스테이지 선택", { MENU_X, MENU_TOP_Y }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"StageSelect"); });
	Button* upgradeBtn = Button::Create(this, L"강화", { MENU_X, MENU_TOP_Y + MENU_BUTTON_GAP }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Upgrade"); });

	for (Button* button : { stageBtn, upgradeBtn })
	{
		button->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		button->SetNineSlice(4, 2);
		button->SetPressOffset(2.f);
		button->SetTextOffset({ 0.f, -1.f });
		button->SetTextColor(RGB(50, 50, 60));
	}

	Button::CreateBack(this, L"Title")->SetPos({ 66.f, 46.f });	// 종이 안 왼쪽 위
}

void LobbyScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void LobbyScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 120.f, 46.f }, { 160.f, 24.f },	// 종이 안 오른쪽 위 (뒤로 버튼과 같은 높이)
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}