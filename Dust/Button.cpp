#include "pch.h"
#include "Button.h"

void Button::Update()
{
	if (GET_KEYDOWN(Key::LBUTTON) && IsMouseOver() && m_onClick)
		m_onClick();
}

void Button::Render(HDC hdc)
{
	bool hover = IsMouseOver();
	GDISelector brush(hdc, hover ? BrushType::ButtonHover : BrushType::Button);
	GDISelector pen(hdc, hover ? PenType::ButtonHover : PenType::Black);
	Utils::DrawRect(hdc, GetPos(), GetSize());
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, RGB(0, 0, 0));
}

bool Button::IsMouseOver() const
{
	Vec2 mouse = Input::GetMousePos();
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	POINT pt{ (LONG)mouse.x, (LONG)mouse.y };
	return ::PtInRect(&rt, pt) != FALSE;
}