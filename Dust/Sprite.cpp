#include "pch.h"
#include "Sprite.h"
#include "ResourceManager.h"

void Sprite::SetTexture(const wstring& key)
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(key);
}

void Sprite::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
}
