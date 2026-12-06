#pragma once
#include "Object.h"
class ResultPanel : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetTitle(const wstring& title) { m_title = title; }
	void SetLines(const vector<wstring>& lines) { m_lines = lines; }
private:
	wstring m_title;        
	vector<wstring> m_lines;
};