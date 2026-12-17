#pragma once
#include "Object.h"
class ResultPanel : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetTitle(const wstring& title) { m_title = title; }
	void SetLines(const vector<wstring>& lines) { m_lines = lines; }
	void SetTitleColor(COLORREF color) { m_titleColor = color; }
private:
	COLORREF m_titleColor = RGB(58, 38, 22);
	wstring m_title;        
	vector<wstring> m_lines;
};