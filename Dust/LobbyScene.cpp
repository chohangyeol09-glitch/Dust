#include "pch.h"
#include "LobbyScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "Button.h"
#include "Background.h"

constexpr float MENU_BUTTON_W = 160.f;
constexpr float MENU_BUTTON_H = 36.f;
constexpr float MENU_BUTTON_GAP = 50.f;
constexpr float MENU_TOP_Y = WINDOW_HEIGHT / 2.f - 20.f;

void LobbyScene::Init()
{
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Lobby");

	Button::Create(this, L"스테이지 선택", { WINDOW_WIDTH / 2.f, MENU_TOP_Y }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"StageSelect"); });
	Button::Create(this, L"강화", { WINDOW_WIDTH / 2.f, MENU_TOP_Y + MENU_BUTTON_GAP }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Upgrade"); });
	Button::Create(this, L"뒤로", { 40.f, 20.f }, { 64.f, 24.f },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Title"); });
}

void LobbyScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void LobbyScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 90.f, 20.f }, { 160.f, 24.f },
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}