#include "pch.h"
#include "NKTScene.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "TestBox.h"
#include "TestBall.h"
#include "MousePusher.h"
#include "DustPan.h"

void NKTScene::Init()
{
	auto* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::BackGround, Layer::Default, true);
	cm->SetLayerCollision(Layer::Default, Layer::Player, true);

	const Vec2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	DustPan* box = AddObject<DustPan>(Layer::BackGround);
	box->SetPos(center);
	box->SetSize({ 64, 64 });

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

	TestBall* ball = AddObject<TestBall>(Layer::Default);
	ball->SetPos(center + Vec2{ -150, 0 });
	ball->SetSize({ 32, 32 });

	MousePusher* pusher = AddObject<MousePusher>(Layer::Player);
	pusher->SetPos(Input::GetMousePos());
	// [TODO B-4] MousePusher 생성자에서 크기를 정하면 이 줄은 지워야 강화가 적용됨
	pusher->SetSize({ 24, 24 });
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
}
