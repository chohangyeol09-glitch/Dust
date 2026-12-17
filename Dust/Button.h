#pragma once
#include "Object.h"
class Scene;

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
	bool IsMouseOver() const;
private:
	wstring m_text;
	std::function<void()> m_onClick;
	bool m_enabled = true;
	std::string m_clickSound = "click";
};