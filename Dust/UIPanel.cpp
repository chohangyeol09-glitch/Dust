#include "pch.h"
#include "UIPanel.h"
#include "Scene.h"

UIPanel* UIPanel::Create(Scene* scene, Vec2 pos, Vec2 size)
{
	UIPanel* panel = scene->AddObject<UIPanel>(Layer::UI);
	panel->SetPos(pos);
	panel->SetSize(size);
	panel->SetZOrder(0); 
	return panel;
}

void UIPanel::Render(HDC hdc)
{
	GDISelector brush(hdc, m_brush);
	GDISelector pen(hdc, m_pen);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}