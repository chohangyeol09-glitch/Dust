#include "pch.h"
#include "UIPanel.h"
#include "Scene.h"
#include "ResourceManager.h"
#include "Texture.h"

UIPanel* UIPanel::Create(Scene* scene, Vec2 pos, Vec2 size)
{
	UIPanel* panel = scene->AddObject<UIPanel>(Layer::UI);
	panel->SetPos(pos);
	panel->SetSize(size);
	panel->SetZOrder(0); 
	return panel;
}

void UIPanel::SetTexture(const wstring& key)
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(key);
}

void UIPanel::Render(HDC hdc)
{
	if (m_tex == nullptr)
	{
		GDISelector brush(hdc, m_brush);
		GDISelector pen(hdc, m_pen);
		Utils::DrawRect(hdc, GetPos(), GetSize());
		return;
	}

	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	int tileW = m_tex->GetWidth();
	int tileH = m_tex->GetHeight();
	for (int y = rt.top; y < rt.bottom; y += tileH)
	{
		for (int x = rt.left; x < rt.right; x += tileW)
		{
			int w = std::min(tileW, (int)rt.right - x);
			int h = std::min(tileH, (int)rt.bottom - y);
			::BitBlt(hdc, x, y, w, h, m_tex->GetTextureDC(), 0, 0, SRCCOPY);
		}
	}

	GDISelector brush(hdc, BrushType::Hollow);
	GDISelector pen(hdc, m_pen);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}