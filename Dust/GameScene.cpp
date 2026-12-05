#include "pch.h"
#include "GameScene.h"
#include "SceneManager.h"
#include "CollisionManager.h"
// 템플릿 메서드
void GameScene::OnUpdate()
{
	m_fade = std::max(0.f, m_fade - fDT / 0.5f);
	if (GET_KEYDOWN(Key::C))
		Time::HitStop(0.1f);
	Time::SetScale(GET_KEY(Key::V) ? 0.5f : 1.f);
	// 게임씬만의 update
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}
void GameScene::OnRender(HDC hdc)
{
	// 게임씬만의 render
	if (m_fade > 0.f)
		Utils::DrawAlpha(hdc,
			{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
			{ WINDOW_WIDTH, WINDOW_HEIGHT },
			RGB(0, 0, 0), (BYTE)(m_fade * 255.f)); // 0 ~ 255
}

void GameScene::Init()
{
	auto* cm = GET_SINGLE(CollisionManager);

}



