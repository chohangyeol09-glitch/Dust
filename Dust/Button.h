#pragma once
#include "Object.h"

class Button : public Object
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetText(const wstring& text) { m_text = text; }
	void SetOnClick(std::function<void()> onClick) { m_onClick = std::move(onClick); }
	void SetEnabled(bool enabled) { m_enabled = enabled; }
	bool IsMouseOver() const;
private:
	wstring m_text;
	std::function<void()> m_onClick;
	bool m_enabled = true;
};