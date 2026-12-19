#include "pch.h"
#include "Texture.h"
#include "Core.h"
#include<assert.h>
Texture::~Texture()
{
	::DeleteDC(m_hFlipDC);       // 거울 판도 붓 → 종이 순서로
	::DeleteObject(m_hFlipBit);
	::DeleteDC(m_hShadowDC);
	::DeleteObject(m_hShadowBit);
	::DeleteObject(m_hMaskBit);
	::DeleteDC(m_hDC);
	::DeleteObject(m_hBit);
}

void Texture::Load(const wstring& filePath)
{
	m_hBit = (HBITMAP)::LoadImage(nullptr, filePath.c_str(), IMAGE_BITMAP
		, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);

	// 엄청 중요한거 지우면 준용쌤이 화냄
	assert(m_hBit);

	m_hDC = ::CreateCompatibleDC(GET_SINGLE(Core)->GetMainDC());
	::SelectObject(m_hDC, m_hBit);
	::GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);
	CreateMask();
	CreateFlipped();
	CreateShadowMask();
}

void Texture::CreateMask()
{
	m_hMaskBit = ::CreateBitmap(m_bitInfo.bmWidth, m_bitInfo.bmHeight,
		1, 1, nullptr);
	HDC maskDC = ::CreateCompatibleDC(m_hDC);
	HBITMAP oldMask = (HBITMAP)::SelectObject(maskDC, m_hMaskBit);
	
	COLORREF oldBkColor = ::SetBkColor(m_hDC, RGB(255, 0, 255));
	::BitBlt(maskDC, 0, 0, m_bitInfo.bmWidth, m_bitInfo.bmHeight,
		m_hDC, 0,0, NOTSRCCOPY);
	::SetBkColor(m_hDC, oldBkColor);
		
	::SelectObject(maskDC, oldMask);
	::DeleteDC(maskDC);
}

void Texture::CreateShadowMask()
{
	int w = GetWidth();
	int h = GetHeight();
	m_hShadowBit = ::CreateBitmap(w, h, 1, 1, nullptr);
	m_hShadowDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hShadowDC, m_hShadowBit);

	// color -> mono copy: pixels equal to the source bk color (magenta) become white(1),
	// everything else (the sprite) becomes black(0).
	COLORREF oldBk = ::SetBkColor(m_hDC, RGB(255, 0, 255));
	::BitBlt(m_hShadowDC, 0, 0, w, h, m_hDC, 0, 0, SRCCOPY);
	::SetBkColor(m_hDC, oldBk);
}

void Texture::CreateFlipped()
{
	int w = GetWidth();
	int h = GetHeight();
	HDC mainDC = GET_SINGLE(Core)->GetMainDC();
	m_hFlipBit = ::CreateCompatibleBitmap(mainDC, w, h);
	m_hFlipDC = ::CreateCompatibleDC(mainDC);
	::SelectObject(m_hFlipDC, m_hFlipBit);
	for (int x = 0; x < w; ++x)
	{
		::BitBlt(m_hFlipDC, w - 1 - x, 0, 1, h, m_hDC, x, 0 ,SRCCOPY);
	}
}
