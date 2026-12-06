#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "Button.h"
void TitleScene::Init()
{
	Button* startButton = AddObject<Button>(Layer::UI);
	startButton->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 + 40 });
	startButton->SetSize({ 200, 56 });
	startButton->SetText(L"스테이지 1 시작");
	startButton->SetOnClick([]()
		{
			GET_SINGLE(GameManager)->StartRun(0);
			GET_SINGLE(SceneManager)->LoadScene(L"Game");
		});
}

void TitleScene::OnUpdate()
{
	// NKT 테스트 씬 진입 (master에서 추가된 기능)
	if (GET_KEYDOWN(Key::N))
		GET_SINGLE(SceneManager)->LoadScene(L"NKT");
}

void TitleScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 50 }, { WINDOW_WIDTH, 60 },
		L"DUST");
}