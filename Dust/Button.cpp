#include "pch.h"
#include "Button.h"
#include "Scene.h"
#include "SceneManager.h"
#include "SoundManager.h"

Button* Button::Create(Scene* scene, const wstring& text, Vec2 pos, Vec2 size,
	std::function<void()> onClick)
{
	Button* button = scene->AddObject<Button>(Layer::UI);
	button->SetPos(pos);
	button->SetSize(size);
	button->SetText(text);
	button->SetOnClick(std::move(onClick));
	button->SetZOrder(1);
	return button;
}

Button* Button::CreateBack(Scene* scene, const wstring& sceneName, float y)
{
	return Create(scene, L"뒤로", { 40.f, y }, { 64.f, 24.f },
		[sceneName]() { GET_SINGLE(SceneManager)->LoadScene(sceneName); });
}

void Button::Update()
{
	if (!m_enabled)
		return;
	if (GET_KEYDOWN(Key::LBUTTON) && IsMouseOver() && m_onClick != nullptr)
	{
		if (!m_clickSound.empty())
			GET_SINGLE(SoundManager)->Play(m_clickSound);
		m_onClick();
	}
}

void Button::Render(HDC hdc)
{
	bool hover = m_enabled && IsMouseOver();
	BrushType brushType = BrushType::White;
	if (!m_enabled)
		brushType = BrushType::LightGray;
	else if (hover)
		brushType = BrushType::LightOrange;
	COLORREF textColor = m_enabled ? RGB(0, 0, 0) : RGB(110, 110, 110);

	GDISelector brush(hdc, brushType);
	GDISelector pen(hdc, hover ? PenType::ButtonHover : PenType::Black);
	Utils::DrawRect(hdc, GetPos(), GetSize());
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, textColor);
}

bool Button::IsMouseOver() const
{
	Vec2 mouse = Input::GetMousePos();
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	POINT pt{ (LONG)mouse.x, (LONG)mouse.y };
	return ::PtInRect(&rt, pt) != false;
}