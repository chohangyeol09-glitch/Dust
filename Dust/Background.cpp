#include "pch.h"
#include "Background.h"
#include "ResourceManager.h"
#include "Texture.h"

void Background::SetTexture(const wstring& key)
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(key);
}

void Background::Render(HDC hdc)
{
	if (m_tex == nullptr) return;
	::StretchBlt(hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,
		m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), SRCCOPY);
}