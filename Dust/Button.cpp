#include "pch.h"
#include "Button.h"

void Button::Update()
{
	if (!m_enabled)
		return;
	if (GET_KEYDOWN(Key::LBUTTON) && IsMouseOver() && m_onClick != nullptr)
		m_onClick();
}

void Button::Render(HDC hdc)
{
	bool hover = m_enabled && IsMouseOver();
	BrushType brushType = BrushType::Button;
	if (!m_enabled)
		brushType = BrushType::ButtonLocked;
	else if (hover)
		brushType = BrushType::ButtonHover;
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