#pragma once
#include "Object.h"
class Scene;
class Texture;

class Button : public Object
{
public:
	static Button* Create(Scene* scene, const wstring& text, Vec2 pos, Vec2 size,
		std::function<void()> onClick = nullptr);
	static Button* CreateBack(Scene* scene, const wstring& sceneName, float y = 20.f);

	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetText(const wstring& text) { m_text = text; }
	void SetOnClick(std::function<void()> onClick) { m_onClick = std::move(onClick); }
	void SetEnabled(bool enabled) { m_enabled = enabled; }
	void SetClickSound(const std::string& key) { m_clickSound = key; }
	void SetTexture(const wstring& key, const wstring& hoverKey = L"", const wstring& pressedKey = L"");
	void SetDisabledTexture(const wstring& key);
	void SetDisabledTextColor(COLORREF color) { m_disabledTextColor = color; }
	void SetNineSlice(int border, int scale = 1) { m_border = border; m_scale = scale; }
	void SetPressOffset(float offset) { m_pressOffset = offset; }
	void SetTextColor(COLORREF color) { m_textColor = color; }
	void SetTextOffset(Vec2 offset) { m_textOffset = offset; }
	bool IsMouseOver() const;
protected:
	void DrawSkin(HDC hdc, Texture* tex, Vec2 pos);
private:
	void RenderBox(HDC hdc, bool hover);
private:
	Texture* m_tex = nullptr;
	Texture* m_hoverTex = nullptr;
	Texture* m_pressedTex = nullptr;
	Texture* m_disabledTex = nullptr;
	int m_border = 0;
	int m_scale = 1;
	float m_pressOffset = 3.f;
	COLORREF m_textColor = RGB(0, 0, 0);
	COLORREF m_disabledTextColor = RGB(110, 110, 110);
	Vec2 m_textOffset{ 0.f, 0.f };
	wstring m_text;
	std::function<void()> m_onClick;
	bool m_enabled = true;
	std::string m_clickSound = "click";
};