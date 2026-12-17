#include "pch.h"
#include "PopupText.h"
#include "SceneManager.h"
#include "Scene.h"
#include "GDISelector.h"
#include "Random.h"

PopupText* PopupText::Spawn(Vec2 pos, const wstring& text, COLORREF color, float delay, bool big)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return nullptr;
	PopupText* p = scene->AddObject<PopupText>(Layer::Effect);
	p->SetPos(pos + Vec2{ Random::Range(-6.f, 6.f), 0.f });
	p->m_text = text;
	p->m_color = color;
	p->m_delay = delay;
	p->m_big = big;
	p->m_vel = { Random::Range(-15.f, 15.f), big ? -40.f : -90.f };
	return p;
}

void PopupText::Update()
{
	if (m_delay > 0.f)
	{
		m_delay -= fDT;
		return;
	}
	m_timer += fDT;
	SetPos(GetPos() + m_vel * fDT);
	m_vel = m_vel * std::exp(-5.f * fDT);
	if (m_timer >= m_life)
		Destroy();
}

void PopupText::Render(HDC hdc)
{
	if (m_delay > 0.f)
		return;
	GDISelector font(hdc, m_big ? FontType::Title : FontType::UI);
	Vec2 pos = GetPos();
	Utils::DrawTextColorBox(hdc, pos + Vec2{ 1.f, 1.f }, GetSize(), m_text, RGB(0, 0, 0));
	Utils::DrawTextColorBox(hdc, pos, GetSize(), m_text, m_color);
}
