#pragma once
#include "Object.h"

class UIPanel : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetBrush(BrushType brush) { m_brush = brush; }
	void SetPen(PenType pen) { m_pen = pen; }
private:
	BrushType m_brush = BrushType::White;
	PenType   m_pen = PenType::Black;
};