#pragma once
#include "Object.h"
class PopupText :
    public Object
{
public:
    static PopupText* Spawn(Vec2 pos, const wstring& text, COLORREF color,
        float delay = 0.f, bool big = false);
    void Update() override;
    void Render(HDC hdc)override;
private:
    wstring m_text;
    COLORREF m_color = RGB(255, 255, 255);
    bool m_big = false;
    float m_delay = 0.f;
    float m_timer = 0.f;
    float m_life = 0.7f;
    Vec2 m_vel;
};

