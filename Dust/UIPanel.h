#pragma once
#include "Object.h"
class Scene;
class Texture;

class UIPanel : public Object
{
public:
	static UIPanel* Create(Scene* scene, Vec2 pos, Vec2 size);

	void Render(HDC hdc) override;

	void SetBrush(BrushType brush) { m_brush = brush; }
	void SetPen(PenType pen) { m_pen = pen; }
	void SetTexture(const wstring& key);
private:
	Texture* m_tex = nullptr;
	BrushType m_brush = BrushType::White;
	PenType   m_pen = PenType::Black;
};