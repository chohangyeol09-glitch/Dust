#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "StageData.h"
#include "Button.h"

constexpr float STAGE_BUTTON_SIZE = 64.f;                     
constexpr float STAGE_BUTTON_GAP = 110.f;                     
constexpr float STAGE_BUTTON_Y = WINDOW_HEIGHT / 2.f + 40.f;
constexpr float UPGRADE_BUTTON_Y = STAGE_BUTTON_Y + 70.f;

void TitleScene::Init()
{
	GameManager* gm = GET_SINGLE(GameManager);
	int stageCount = StageData::GetStageCount();
	for (int i = 0; i < stageCount; ++i)
	{
		Button* button = AddObject<Button>(Layer::UI);
		float x = WINDOW_WIDTH / 2.f + (i - (stageCount - 1) / 2.f) * STAGE_BUTTON_GAP;
		button->SetPos({ x, STAGE_BUTTON_Y });
		button->SetSize({ STAGE_BUTTON_SIZE, STAGE_BUTTON_SIZE });
		button->SetText(std::to_wstring(i + 1));
		button->SetEnabled(gm->IsStageUnlocked(i));
		button->SetOnClick([i]()
			{
				GET_SINGLE(GameManager)->StartRun(i);
				GET_SINGLE(SceneManager)->LoadScene(L"Game");
			});
	}

	Button* upgrade = AddObject<Button>(Layer::UI);
	upgrade->SetPos({ WINDOW_WIDTH / 2.f, UPGRADE_BUTTON_Y });
	upgrade->SetSize({ 120.f, 32.f });
	upgrade->SetText(L"강화");
	upgrade->SetOnClick([]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Upgrade");
		});
}

void TitleScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::N))
		GET_SINGLE(SceneManager)->LoadScene(L"NKT");
}

void TitleScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 50 }, { WINDOW_WIDTH, 60 },
		L"DUST");
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 90.f, 20.f }, { 160.f, 24.f },
		std::format(L"돈: {}G", GET_SINGLE(GameManager)->GetMoney()),
		RGB(0, 0, 0), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}