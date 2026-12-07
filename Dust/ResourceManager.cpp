#include "pch.h"
#include "ResourceManager.h"

bool ResourceManager::Init()
{
	RegisterBrushes();
	RegisterPens();
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	if (!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	return true;
}

void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
	m_brushes[(int)BrushType::White] = ::CreateSolidBrush(RGB(255, 255, 255));
	m_brushes[(int)BrushType::Wall] = ::CreateSolidBrush(RGB(120, 120, 120));
	m_brushes[(int)BrushType::NormalDust] = ::CreateSolidBrush(RGB(45, 45, 45));
	m_brushes[(int)BrushType::Button] = ::CreateSolidBrush(RGB(245, 245, 245));
	m_brushes[(int)BrushType::ButtonHover] = ::CreateSolidBrush(RGB(255, 230, 150));
	m_brushes[(int)BrushType::ButtonLocked] = ::CreateSolidBrush(RGB(180, 180, 180));
	m_brushes[(int)BrushType::FastDust] = ::CreateSolidBrush(RGB(150, 150, 150));
	m_brushes[(int)BrushType::HeavyDust] = ::CreateSolidBrush(RGB(230, 130, 40));
	m_brushes[(int)BrushType::SplitterDust] = ::CreateSolidBrush(RGB(240, 140, 200));
	m_brushes[(int)BrushType::Orange] = ::CreateSolidBrush(RGB(255, 170, 60));
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_pens[(int)PenType::Black] = ::CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	m_pens[(int)PenType::ButtonHover] = ::CreatePen(PS_SOLID, 2, RGB(230, 120, 0));
	m_pens[(int)PenType::Link] = ::CreatePen(PS_SOLID, 2, RGB(150, 150, 150));
	m_pens[(int)PenType::LinkActive] = ::CreatePen(PS_SOLID, 3, RGB(230, 120, 0));
}

void ResourceManager::Release()
{
	for (int i = 0; i < (int)PenType::END; ++i)
	{
		::DeleteObject(m_pens[i]);
	}
	for (int i = 1; i < (int)BrushType::END; ++i)
	{
		::DeleteObject(m_brushes[i]);
	}

	m_textures.clear();
}

Texture* ResourceManager::GetTexture(const wstring& key) const
{
	auto iter = m_textures.find(key);
	if (iter == m_textures.end())
		return nullptr;
	return iter->second.get();
}

void ResourceManager::RegisterTextures()
{
	LoadTexture(L"Player", L"Texture\\water_player.bmp");
	LoadTexture(L"Player_m", L"Texture\\water_player_m.bmp");
	LoadTexture(L"Player_walk", L"Texture\\water_walk_sheet.bmp");
	LoadTexture(L"Player_splash", L"Texture\\water_splash_sheet.bmp");
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

