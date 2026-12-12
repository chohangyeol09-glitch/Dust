#include "pch.h"
#include "UIPanel.h"

void UIPanel::Render(HDC hdc)
{
	GDISelector brush(hdc, m_brush);
	GDISelector pen(hdc, m_pen);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}