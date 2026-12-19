#include "pch.h"
#include "ResourceManager.h"

bool ResourceManager::Init()
{
	RegisterBrushes();
	RegisterPens();
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath / L"Resource";
	if (!fs::exists(m_resPath))
		m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	if (!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	RegisterFonts();
	return true;
}

void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
	m_brushes[(int)BrushType::White] = ::CreateSolidBrush(RGB(245, 245, 245));
	m_brushes[(int)BrushType::Gray] = ::CreateSolidBrush(RGB(120, 120, 120));
	m_brushes[(int)BrushType::Black] = ::CreateSolidBrush(RGB(10, 10, 10));
	m_brushes[(int)BrushType::Orange] = ::CreateSolidBrush(RGB(255, 125, 0));
	m_brushes[(int)BrushType::LightOrange] = ::CreateSolidBrush(RGB(255, 177, 100));
	m_brushes[(int)BrushType::LightGray] = ::CreateSolidBrush(RGB(180, 180, 180));
	m_brushes[(int)BrushType::Blue] = ::CreateSolidBrush(RGB(70, 160, 235));
	m_brushes[(int)BrushType::LightBlue] = ::CreateSolidBrush(RGB(140, 205, 250));
	m_brushes[(int)BrushType::Green] = ::CreateSolidBrush(RGB(120, 205, 95));
	m_brushes[(int)BrushType::Red] = ::CreateSolidBrush(RGB(230, 70, 70));
	m_brushes[(int)BrushType::Yellow] = ::CreateSolidBrush(RGB(250, 215, 60));
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_pens[(int)PenType::Black] = ::CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	m_pens[(int)PenType::ButtonHover] = ::CreatePen(PS_SOLID, 2, RGB(230, 120, 0));
	m_pens[(int)PenType::LinkOn] = ::CreatePen(PS_SOLID, 2, RGB(60, 60, 60));
	m_pens[(int)PenType::LinkOff] = ::CreatePen(PS_SOLID, 1, RGB(190, 190, 190));
}

void ResourceManager::RegisterFonts()
{
	m_fontFile = m_resPath / L"Font" / L"Mona12.ttf";
	::AddFontResourceEx(m_fontFile.c_str(), FR_PRIVATE, nullptr);

	auto make = [](int height, int weight, const wchar_t* face)
		{
			return ::CreateFont(-height, 0, 0, 0, weight, FALSE, FALSE, FALSE,
				HANGUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
				NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
		};
	m_fonts[(int)FontType::Title] = make(48, FW_NORMAL, L"Mona12");
	m_fonts[(int)FontType::UI] = make(12, FW_NORMAL, L"Mona12");
	m_fonts[(int)FontType::Popup] = make(18, FW_NORMAL, L"Mona12");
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
	for (int i = 0; i < (int)FontType::END; ++i)
	{
		::DeleteObject(m_fonts[i]);
	}
	::RemoveFontResourceEx(m_fontFile.c_str(), FR_PRIVATE, nullptr);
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
	LoadTexture(L"Dust_Normal", L"Texture\\dust_normal.bmp");
	LoadTexture(L"Dust_Normal_m", L"Texture\\dust_normal_m.bmp");
	LoadTexture(L"Dust_Fast", L"Texture\\dust_fast.bmp");
	LoadTexture(L"Dust_Fast_m", L"Texture\\dust_fast_m.bmp");
	LoadTexture(L"Dust_Heavy", L"Texture\\dust_heavy.bmp");
	LoadTexture(L"Dust_Heavy_m", L"Texture\\dust_heavy_m.bmp");
	LoadTexture(L"Dust_Split", L"Texture\\dust_split.bmp");
	LoadTexture(L"Dust_Split_m", L"Texture\\dust_split_m.bmp");
	LoadTexture(L"Dust_Golden", L"Texture\\dust_golden.bmp");
	LoadTexture(L"Dust_Golden_m", L"Texture\\dust_golden_m.bmp");
	LoadTexture(L"Dust_Stain", L"Texture\\dust_stain.bmp");
	LoadTexture(L"Dust_Stain_m", L"Texture\\dust_stain_m.bmp");

	LoadTexture(L"Btn_Green", L"Texture\\btn_green.bmp");
	LoadTexture(L"Btn_Green_Hover", L"Texture\\btn_green_hover.bmp");
	LoadTexture(L"Btn_Green_Pressed", L"Texture\\btn_green_pressed.bmp");
	LoadTexture(L"Btn_Blue", L"Texture\\btn_blue.bmp");
	LoadTexture(L"Btn_Blue_Hover", L"Texture\\btn_blue_hover.bmp");
	LoadTexture(L"Btn_Blue_Pressed", L"Texture\\btn_blue_pressed.bmp");
	LoadTexture(L"Btn_Orange", L"Texture\\btn_orange.bmp");
	LoadTexture(L"Btn_Orange_Hover", L"Texture\\btn_orange_hover.bmp");
	LoadTexture(L"Btn_Orange_Pressed", L"Texture\\btn_orange_pressed.bmp");
	LoadTexture(L"Btn_Gray", L"Texture\\btn_gray.bmp");
	LoadTexture(L"Btn_Red", L"Texture\\btn_red.bmp");
	LoadTexture(L"Btn_Red_Hover", L"Texture\\btn_red_hover.bmp");
	LoadTexture(L"Btn_Red_Pressed", L"Texture\\btn_red_pressed.bmp");
	LoadTexture(L"Btn_White", L"Texture\\btn_white.bmp");
	LoadTexture(L"Btn_White_Hover", L"Texture\\btn_white_hover.bmp");
	LoadTexture(L"Btn_White_Pressed", L"Texture\\btn_white_pressed.bmp");
	LoadTexture(L"Panel_Paper", L"Texture\\btn_paper.bmp");

	LoadTexture(L"RobotVacuum", L"Texture\\robot_vacuum.bmp");
	LoadTexture(L"StageDoor", L"Texture\\stage_door.bmp");
	LoadTexture(L"StageDoor_Locked", L"Texture\\stage_door_locked.bmp");
	LoadTexture(L"UI_Wood", L"Texture\\ui_wood.bmp");
	LoadTexture(L"Icon_Robot", L"Texture\\icon_robot.bmp");
	LoadTexture(L"Icon_Vacuum", L"Texture\\icon_vacuum.bmp");
	LoadTexture(L"Icon_Pan", L"Texture\\icon_pan.bmp");
	LoadTexture(L"Icon_Broom", L"Texture\\icon_broom.bmp");
	LoadTexture(L"Icon_Mop", L"Texture\\icon_mop.bmp");

	LoadTexture(L"BroomStick", L"Texture\\broom_stick.bmp");
	LoadTexture(L"BroomStick_m", L"Texture\\broom_stick_m.bmp");
	LoadTexture(L"WetBroom", L"Texture\\WetBroom.bmp");
	LoadTexture(L"WetBroom_m", L"Texture\\WetBroom_m.bmp");
	LoadTexture(L"dustEffect", L"Texture\\dust_effect.bmp");
	LoadTexture(L"dustEffect_m", L"Texture\\dust_effect_m.bmp");
	LoadTexture(L"VacuumFx", L"Texture\\VaccumEffect.bmp");

	LoadTexture(L"DustPan", L"Texture\\DustPan.bmp");
	LoadTexture(L"DustPan_m", L"Texture\\DustPan_m.bmp");

	LoadTexture(L"BG_Title", L"Texture\\bg_title.bmp");
	LoadTexture(L"Title_Logo", L"Texture\\title_logo.bmp");	// 152x67 x 10 frames
	LoadTexture(L"HUD_Timer", L"Texture\\hud_timer.bmp");				// 26x28, 시계판 중심 (13,16) 반지름 9
	LoadTexture(L"HUD_Timer_Over", L"Texture\\hud_timer_over.bmp");	// 같은 그림에서 시계판 종이만 투명 (눈금이 부채꼴 위에 오게)
	LoadTexture(L"HUD_Quota", L"Texture\\hud_quota.bmp");				// 136x18, 바 안쪽 x 17~123, y 2~15
	LoadTexture(L"Stain", L"Texture\\stain.bmp");						// 16x16, 흔적 크기 32로 2배
	LoadTexture(L"BG_Lobby", L"Texture\\bg_lobby.bmp");
	LoadTexture(L"BG_StageSelect", L"Texture\\bg_stage_select.bmp");
	LoadTexture(L"BG_Upgrade", L"Texture\\bg_upgrade.bmp");
	LoadTexture(L"BG_Floor_Wood", L"Texture\\BG_floor_wood.bmp");
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

