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
#include "Animator.h"

constexpr float MENU_BUTTON_W = 140.f;
constexpr float MENU_BUTTON_H = 32.f;
constexpr float MENU_TOP_Y = WINDOW_HEIGHT / 2.f + 40.f;
constexpr float MENU_GAP = 44.f;
constexpr int   TITLE_DUST_COUNT = 6;
// 제목 로고: 152x67 그림 10프레임, 배경과 같은 2배로 그림
constexpr int   LOGO_FRAME_W = 152;
constexpr int   LOGO_FRAME_H = 67;
constexpr int   LOGO_FRAME_COUNT = 10;
constexpr float LOGO_FRAME_TIME = 0.6f;	// 한 프레임 시간(초), 클수록 느림
constexpr float LOGO_SCALE = 2.f;
constexpr float LOGO_CENTER_Y = 122.f;	// 버튼(y 204~)과 겹치지 않게

void TitleScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_main.wav");
	AddObject<Background>(Layer::BackGround)->SetTexture(L"BG_Title");

	CollisionManager* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::Wall, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);

	Wall::CreateScreenWalls(this);
	SpawnDusts();

	Object* logo = AddObject<Object>(Layer::Effect);	// 먼지(Layer::Dust)보다 위, 버튼(UI)보다 아래
	logo->SetPos({ WINDOW_WIDTH / 2.f, LOGO_CENTER_Y });
	logo->SetSize({ LOGO_FRAME_W * LOGO_SCALE, LOGO_FRAME_H * LOGO_SCALE });
	Animator* logoAnim = logo->AddComponent<Animator>();
	logoAnim->AddAnimation(L"Peek", L"Title_Logo", { 0, 0 }, { LOGO_FRAME_W, LOGO_FRAME_H }, { LOGO_FRAME_W, 0 },
		LOGO_FRAME_COUNT, LOGO_FRAME_TIME, true);
	logoAnim->Play(L"Peek");

	Button* startBtn = Button::Create(this, L"시작하기", { WINDOW_WIDTH / 2.f, MENU_TOP_Y }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"Lobby"); });
	Button* quitBtn = Button::Create(this, L"종료", { WINDOW_WIDTH / 2.f, MENU_TOP_Y + MENU_GAP }, { MENU_BUTTON_W, MENU_BUTTON_H },
		[]() { ::PostQuitMessage(0); });

	for (Button* button : { startBtn, quitBtn })
	{
		button->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		button->SetNineSlice(4, 2);
		button->SetPressOffset(2.f);
		button->SetTextOffset({ 0.f, -1.f });
		button->SetTextColor(RGB(50, 50, 60));
	}
}

void TitleScene::OnUpdate()
{
	if (GET_CHEAT(Key::N))
		GET_SINGLE(SceneManager)->LoadScene(L"NKT");
}

void TitleScene::OnRender(HDC hdc)
{
	// 제목은 Init에서 만든 로고 오브젝트(Animator)가 그림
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