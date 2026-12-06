#include "pch.h"
#include "ResultPanel.h"

constexpr BYTE  DIM_ALPHA = 150; 
constexpr float TITLE_Y = 32.f;  
constexpr float LINE_Y = 74.f;   
constexpr float LINE_OFFSET = 26.f; 
constexpr float TEXT_HEIGHT = 24.f;

void ResultPanel::Render(HDC hdc)
{
	Utils::DrawAlpha(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 }, { WINDOW_WIDTH, WINDOW_HEIGHT },
		RGB(0, 0, 0), DIM_ALPHA);

	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	{
		GDISelector brush(hdc, BrushType::White);
		GDISelector pen(hdc, PenType::Black);
		Utils::DrawRect(hdc, pos, size);
	}

	float top = pos.y - size.y / 2.f;
	Utils::DrawTextColorBox(hdc, { pos.x, top + TITLE_Y }, { size.x, TEXT_HEIGHT }, m_title);
	for (size_t i = 0; i < m_lines.size(); ++i)
	{
		float y = top + LINE_Y + LINE_OFFSET * (float)i;
		Utils::DrawTextColorBox(hdc, { pos.x, y }, { size.x, TEXT_HEIGHT }, m_lines[i]);
	}
}