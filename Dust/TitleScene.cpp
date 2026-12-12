#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "Button.h"
#include "Background.h"

constexpr float MENU_BUTTON_W = 140.f;
constexpr float MENU_BUTTON_H = 32.f;
constexpr float MENU_TOP_Y = WINDOW_HEIGHT / 2.f + 40.f;
constexpr float MENU_GAP = 44.f;

void TitleScene::Init()
{
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Title");

	Button::Create(this, L"시작하기", { WINDOW_WIDTH / 2.f, MENU_TOP_Y }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Lobby"); });
	Button::Create(this, L"종료", { WINDOW_WIDTH / 2.f, MENU_TOP_Y + MENU_GAP }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { ::PostQuitMessage(0); });
}

void TitleScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::N))
		GET_SINGLE(SceneManager)->LoadScene(L"NKT");
}

void TitleScene::OnRender(HDC hdc)
{
	GDISelector font(hdc, FontType::Title);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 50 }, { WINDOW_WIDTH, 60 },
		L"DUST");
}