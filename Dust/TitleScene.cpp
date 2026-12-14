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

constexpr float MENU_BUTTON_W = 140.f;
constexpr float MENU_BUTTON_H = 32.f;
constexpr float MENU_TOP_Y = WINDOW_HEIGHT / 2.f + 40.f;
constexpr float MENU_GAP = 44.f;
constexpr int   TITLE_DUST_COUNT = 6;
constexpr float TITLE_WALL_THICK = 64.f;

void TitleScene::Init()
{
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Title");

	auto cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::Wall, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);

	CreateWalls();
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
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 50 }, { WINDOW_WIDTH, 60 },
		L"DUST");
}

void TitleScene::CreateWalls()
{
	const float w = (float)WINDOW_WIDTH;
	const float h = (float)WINDOW_HEIGHT;
	const float half = TITLE_WALL_THICK / 2.f;
	CreateWall({ w / 2.f, -half }, { w + TITLE_WALL_THICK * 2.f, TITLE_WALL_THICK });
	CreateWall({ w / 2.f, h + half }, { w + TITLE_WALL_THICK * 2.f, TITLE_WALL_THICK });
	CreateWall({ -half, h / 2.f }, { TITLE_WALL_THICK, h + TITLE_WALL_THICK * 2.f });
	CreateWall({ w + half, h / 2.f }, { TITLE_WALL_THICK, h + TITLE_WALL_THICK * 2.f });
}

void TitleScene::CreateWall(Vec2 pos, Vec2 size)
{
	Wall* wall = AddObject<Wall>(Layer::Wall);
	wall->SetPos(pos);
	wall->SetSize(size);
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