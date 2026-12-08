#include "pch.h"
#include "NKTScene.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "TestBox.h"
#include "TestBall.h"
#include "MousePusher.h"
#include "DustPan.h"
#include "GameManager.h"

void NKTScene::Init()
{
	auto* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::BackGround, Layer::Default, true);
	cm->SetLayerCollision(Layer::Default, Layer::Player, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Default, true);

	auto* gm =  GET_SINGLE(GameManager);
	gm->ResetRoundScore();

	const Vec2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	//쓰레받기
	DustPan* box = AddObject<DustPan>(Layer::BackGround);
	box->SetPos(center);
	box->SetSize({ 64, 64 });

	//벽
	auto addWall = [this](Vec2 pos, Vec2 size)
		{
			TestBox* wall = AddObject<TestBox>(Layer::BackGround);
			wall->SetPos(pos);
			wall->SetSize(size);
		};
	constexpr float W = (float)WINDOW_WIDTH;
	constexpr float H = (float)WINDOW_HEIGHT;
	constexpr float T = 40.f;
	addWall({ W / 2, -T / 2 },    { W + T * 2, T });
	addWall({ W / 2, H + T / 2 }, { W + T * 2, T });
	addWall({ -T / 2, H / 2 },    { T, H + T * 2 });
	addWall({ W + T / 2, H / 2 }, { T, H + T * 2 });

	//먼지
	for (int i = 0; i < 6; ++i)
	{
		TestBall* dust = AddObject<TestBall>(Layer::Default);
		dust->SetPos(center + Vec2{ -150 - 40 * i, 0 });
		dust->SetSize({ 32, 32 });
		dust->SetGrade(Grade::Common);
	}

	//빗자루
	MousePusher* pusher = AddObject<MousePusher>(Layer::Player);
	pusher->SetPos(Input::GetMousePos());
	pusher->SetSize({ 32, 48 });
}

void NKTScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void NKTScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, {30, 10}, { WINDOW_WIDTH, 100 },
		L"NKT");

	int score = GET_SINGLE(GameManager)->GetRoundScore();
	Utils::DrawTextColorBox(hdc, 
		{ WINDOW_WIDTH / 2, 20 }, { WINDOW_WIDTH, 30 },
		L"Score : " + std::to_wstring(score));
}
