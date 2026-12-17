#include "pch.h"
#include "Button.h"
#include "Scene.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "ResourceManager.h"

Button* Button::Create(Scene* scene, const wstring& text, Vec2 pos, Vec2 size,
	std::function<void()> onClick)
{
	Button* button = scene->AddObject<Button>(Layer::UI);
	button->SetPos(pos);
	button->SetSize(size);
	button->SetText(text);
	button->SetOnClick(std::move(onClick));
	button->SetZOrder(1);
	return button;
}

Button* Button::CreateBack(Scene* scene, const wstring& sceneName, float y)
{
	Button* button = Create(scene, L"뒤로", { 40.f, y }, { 64.f, 24.f },
		[sceneName]() { GET_SINGLE(SceneManager)->LoadScene(sceneName); });
	button->SetTexture(L"Btn_Red", L"Btn_Red_Hover", L"Btn_Red_Pressed");
	button->SetNineSlice(4, 2);
	button->SetPressOffset(2.f);
	button->SetTextOffset({ 0.f, -1.f });
	button->SetTextColor(RGB(92, 26, 36));
	return button;
}

void Button::Update()
{
	if (!m_enabled)
		return;
	if (GET_KEYDOWN(Key::LBUTTON) && IsMouseOver() && m_onClick != nullptr)
	{
		if (!m_clickSound.empty())
			GET_SINGLE(SoundManager)->Play(m_clickSound);
		m_onClick();
	}
}

void Button::SetTexture(const wstring& key, const wstring& hoverKey, const wstring& pressedKey)
{
	ResourceManager* rm = GET_SINGLE(ResourceManager);
	m_tex = key.empty() ? nullptr : rm->GetTexture(key);
	m_hoverTex = hoverKey.empty() ? nullptr : rm->GetTexture(hoverKey);
	m_pressedTex = pressedKey.empty() ? nullptr : rm->GetTexture(pressedKey);
}

void Button::SetDisabledTexture(const wstring& key)
{
	m_disabledTex = key.empty() ? nullptr : GET_SINGLE(ResourceManager)->GetTexture(key);
}

void Button::Render(HDC hdc)
{
	bool hover = m_enabled && IsMouseOver();

	if (m_tex == nullptr)
	{
		RenderBox(hdc, hover);
		return;
	}

	bool pressed = hover && GET_KEY(Key::LBUTTON);

	Texture* tex = (!m_enabled && m_disabledTex != nullptr) ? m_disabledTex : m_tex;
	Vec2 pos = GetPos();
	Vec2 textPos = GetPos() + m_textOffset;
	if (pressed)
	{
		if (m_pressedTex != nullptr)
			tex = m_pressedTex;
		else
			pos.y += m_pressOffset;
		textPos.y += m_pressOffset;
	}
	else if (hover && m_hoverTex != nullptr)
	{
		tex = m_hoverTex;
	}

	DrawSkin(hdc, tex, pos);

	if (hover && !pressed && m_hoverTex == nullptr)
	{
		GDISelector brush(hdc, BrushType::Hollow);
		GDISelector pen(hdc, PenType::ButtonHover);
		Utils::DrawRect(hdc, pos, GetSize());
	}

	if (!m_text.empty())
	{
		COLORREF color = m_enabled ? m_textColor : m_disabledTextColor;
		Utils::DrawTextColorBox(hdc, textPos, GetSize(), m_text, color);
	}
}

void Button::DrawSkin(HDC hdc, Texture* tex, Vec2 pos)
{
	if (m_border > 0)
		Utils::DrawNineSlice(hdc, tex, pos, GetSize(), m_border, m_scale);
	else
		Utils::DrawTexture(hdc, tex, pos, GetSize());
}

void Button::RenderBox(HDC hdc, bool hover)
{
	BrushType brushType = BrushType::White;
	if (!m_enabled)
		brushType = BrushType::LightGray;
	else if (hover)
		brushType = BrushType::LightOrange;
	COLORREF textColor = m_enabled ? RGB(0, 0, 0) : RGB(110, 110, 110);

	GDISelector brush(hdc, brushType);
	GDISelector pen(hdc, hover ? PenType::ButtonHover : PenType::Black);
	Utils::DrawRect(hdc, GetPos(), GetSize());
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, textColor);
}

bool Button::IsMouseOver() const
{
	Vec2 mouse = Input::GetMousePos();
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	POINT pt{ (LONG)mouse.x, (LONG)mouse.y };
	return ::PtInRect(&rt, pt) != false;
}