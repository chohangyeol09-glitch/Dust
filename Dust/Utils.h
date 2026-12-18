#pragma once
// 인라인 함수로 Utils 집합
class Texture;
enum class BrushType;
namespace Utils
{
	inline RECT MakeRect(Vec2 pos, Vec2 size)
	{
		return RECT
		{
			(LONG)(pos.x - size.x / 2),
			(LONG)(pos.y - size.y / 2),
			(LONG)(pos.x + size.x / 2),
			(LONG)(pos.y + size.y / 2)
		};		
	}
	// 사각형
	inline void DrawRect(HDC hdc, Vec2 pos, Vec2 size)
	{
		RECT rt = MakeRect(pos, size);
		::Rectangle(hdc, rt.left, rt.top, rt.right, rt.bottom);
	}
	// 타원
	inline void DrawEllipse(HDC hdc, Vec2 pos, Vec2 size)
	{
		RECT rt = MakeRect(pos, size);
		::Ellipse(hdc, rt.left, rt.top, rt.right, rt.bottom);
	}
	// 선
	inline void DrawLine(HDC hdc, Vec2 from, Vec2 to)
	{
		::MoveToEx(hdc, (int)from.x, (int)from.y, nullptr);
		::LineTo(hdc, (int)to.x, (int)to.y);
	}
	// 글자 - 위치
	inline void DrawTextColor(HDC hdc, Vec2 pos, const wstring& text,
								COLORREF color = RGB(0,0,0))
	{
		::SetBkMode(hdc, TRANSPARENT); // 투명 고정
		::SetTextColor(hdc, color);
		::TextOut(hdc, (int)pos.x, (int)pos.y, text.c_str(), text.length());
	}
	// 글자 - 박스에다가 
	inline void DrawTextColorBox(HDC hdc, Vec2 pos, Vec2 size, 
		const wstring& text, COLORREF color = RGB(0, 0, 0),
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE)
	{
		RECT rt = MakeRect(pos, size);
		::SetBkMode(hdc, TRANSPARENT); // 투명 고정
		::SetTextColor(hdc, color);		
		::DrawText(hdc, text.c_str(), text.length(), &rt, format);
	}
	
	void DrawTexture(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size);
	void DrawTextureRotated(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, float deg);
	void DrawAlpha(HDC hdc, Vec2 pos, Vec2 size, COLORREF color, BYTE alpha);
	void DrawTextureAlpha(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, BYTE alpha);
	void DrawShadow(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, Vec2 srcPos, Vec2 srcSize, BYTE alpha);
	void DrawSlice(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, int border, int scale = 1);
	void DrawBar(HDC hdc, Vec2 pos, Vec2 size, float ratio, BrushType fill, const wstring& text = L"");
}