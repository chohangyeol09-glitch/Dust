#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "Button.h"
#include "Background.h"
#include "CollisionManager.h"
#include "Dust.h"
#include "DustData.h"
#include "Wall.h"
#include "Random.h"
#include "SoundManager.h"

constexpr float MENU_BUTTON_W = 140.f;
constexpr float MENU_BUTTON_H = 32.f;
constexpr float MENU_TOP_Y = WINDOW_HEIGHT / 2.f + 40.f;
constexpr float MENU_GAP = 44.f;
constexpr int   TITLE_DUST_COUNT = 6;

void TitleScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_main.wav");
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Title");

	CollisionManager* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::Wall, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);

	Wall::CreateScreenWalls(this);
	SpawnDusts();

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
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 50.f },
		{ (float)WINDOW_WIDTH, 60.f }, L"DUST");
}

void TitleScene::SpawnDusts()
{
	float r = DustData::GetInfo(DustType::Normal).size / 2.f;
	for (int i = 0; i < TITLE_DUST_COUNT; ++i)
	{
		Vec2 pos{ Random::Range(r, WINDOW_WIDTH - r), Random::Range(r, WINDOW_HEIGHT - r) };
		Dust::Spawn(DustType::Normal, pos);
	}
}